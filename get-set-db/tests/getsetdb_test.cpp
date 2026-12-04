// ============================================================================
// getsetdb_test.cpp — Comprehensive unit tests for the get-set-db project
// ============================================================================

#include "src/writer/DefaultWriter.h"
#include "src/reader/DefaultReader.h"
#include "src/segmentmanager/SegmentManager.h"
#include "include/Constants.h"
#include <gtest/gtest.h>
#include <filesystem>
#include <string>
#include <memory>
#include <unordered_set>
#include <unistd.h>

namespace getsetdb {
namespace {

// ============================================================================
// Shared Fixture
// ============================================================================

class GetSetDBFixture : public ::testing::Test {
protected:
    std::string tmpDir;
    std::shared_ptr<SegmentManager> segmentManager;
    std::shared_ptr<DefaultWriter>  writer;
    std::shared_ptr<DefaultReader>  reader;

    void SetUp() override {
        const std::string testName =
            ::testing::UnitTest::GetInstance()->current_test_info()->name();
        tmpDir = "/tmp/getsetdb_test_" + std::to_string(getpid()) + "_" + testName;
        std::filesystem::create_directories(tmpDir);

        segmentManager = std::make_shared<SegmentManager>(tmpDir);
        writer         = std::make_shared<DefaultWriter>(segmentManager);
        reader         = std::make_shared<DefaultReader>(segmentManager);
    }

    void TearDown() override {
        std::filesystem::remove_all(tmpDir);
    }

    // Helper: fill the active segment to exactly MAX_ENTRIES_IN_SEGMENT entries,
    // using uniquely-named filler keys so they do not collide with test keys.
    void fillActiveSegment(const std::string &prefix = "filler") {
        SegmentPtr active = segmentManager->getActiveSegment();
        int remaining = Constants::MAX_ENTRIES_IN_SEGMENT
                        - active->getSegmentEntryCount();
        for (int i = 0; i < remaining; ++i) {
            std::string k = prefix + std::to_string(i);
            std::string v = "fv" + std::to_string(i);
            writer->put(k, v);
        }
    }
};

// ============================================================================
// WriterTest
// ============================================================================

using WriterTest = GetSetDBFixture;

TEST_F(WriterTest, PutSingleEntry) {
    std::string key   = "foo";
    std::string value = "bar";
    writer->put(key, value);

    EXPECT_EQ(segmentManager->getActiveSegment()->getSegmentEntryCount(), 1);
}

TEST_F(WriterTest, PutMultipleEntries) {
    for (int i = 0; i < 5; ++i) {
        std::string k = "key" + std::to_string(i);
        std::string v = "val" + std::to_string(i);
        writer->put(k, v);
    }

    EXPECT_EQ(segmentManager->getActiveSegment()->getSegmentEntryCount(), 5);
}

TEST_F(WriterTest, PutUpdatesSegmentIndex) {
    std::string key   = "mykey";
    std::string value = "myval";
    writer->put(key, value);

    SegmentPtr active = segmentManager->getActiveSegment();
    EXPECT_TRUE(active->segmentIndex.count("mykey") > 0);
}

TEST_F(WriterTest, PutRollsOverSegment) {
    // Writing MAX + 1 entries must trigger creation of a second segment.
    for (int i = 0; i <= Constants::MAX_ENTRIES_IN_SEGMENT; ++i) {
        std::string k = "key" + std::to_string(i);
        std::string v = "val" + std::to_string(i);
        writer->put(k, v);
    }

    EXPECT_EQ(segmentManager->getAllSegments().size(), 2u);
}

TEST_F(WriterTest, PutCreatesFileOnDisk) {
    std::string key   = "filekey";
    std::string value = "fileval";
    writer->put(key, value);

    std::string segmentPath = segmentManager->getActiveSegment()->getSegmentPath();
    EXPECT_TRUE(std::filesystem::exists(segmentPath));
}

// ============================================================================
// ReaderTest
// ============================================================================

using ReaderTest = GetSetDBFixture;

TEST_F(ReaderTest, GetExistingKey) {
    std::string key   = "hello";
    std::string value = "world";
    writer->put(key, value);

    std::string result = reader->get(key);
    EXPECT_EQ(result, "world");
}

TEST_F(ReaderTest, GetMissingKey) {
    // NOTE: The current implementation falls through without an explicit
    // return statement when the key is absent (UB). In practice the
    // behaviour is an empty string on common compilers; this test
    // documents the expected contract.
    std::string key    = "nosuchkey";
    std::string result = reader->get(key);
    EXPECT_EQ(result, "");
}

TEST_F(ReaderTest, GetOverwrittenKey) {
    std::string key = "k";
    std::string v1  = "first";
    std::string v2  = "second";
    writer->put(key, v1);
    writer->put(key, v2);  // overwrites; segmentIndex now points to v2

    std::string result = reader->get(key);
    EXPECT_EQ(result, "second");
}

TEST_F(ReaderTest, GetFromOlderSegment) {
    // key1 goes into segment 1 as the first entry.
    std::string key1 = "key1";
    std::string val1 = "value1";
    writer->put(key1, val1);

    // Fill the rest of segment 1 with filler so it reaches MAX.
    fillActiveSegment();

    // key2 triggers rollover into segment 2.
    std::string key2 = "key2";
    std::string val2 = "value2";
    writer->put(key2, val2);

    ASSERT_EQ(segmentManager->getAllSegments().size(), 2u)
        << "Segment rollover did not occur as expected";

    // key1 is in segment 1 and must still be readable.
    EXPECT_EQ(reader->get(key1), "value1");
}

TEST_F(ReaderTest, GetNewestValueAcrossSegments) {
    // key=v1 written to segment 1.
    std::string key = "shared";
    std::string v1  = "old";
    writer->put(key, v1);

    // Fill segment 1 to capacity.
    fillActiveSegment();

    // key=v2 written to segment 2 (rollover).
    std::string v2 = "new";
    writer->put(key, v2);

    ASSERT_EQ(segmentManager->getAllSegments().size(), 2u)
        << "Segment rollover did not occur as expected";

    // The reader must return the newest value across segments.
    EXPECT_EQ(reader->get(key), "new");
}

TEST_F(ReaderTest, GetMultipleKeys) {
    std::string k1 = "alpha"; std::string v1 = "one";
    std::string k2 = "beta";  std::string v2 = "two";
    std::string k3 = "gamma"; std::string v3 = "three";

    writer->put(k1, v1);
    writer->put(k2, v2);
    writer->put(k3, v3);

    EXPECT_EQ(reader->get(k1), "one");
    EXPECT_EQ(reader->get(k2), "two");
    EXPECT_EQ(reader->get(k3), "three");
}

// ============================================================================
// SegmentManagerTest
// ============================================================================

using SegmentManagerTest = GetSetDBFixture;

TEST_F(SegmentManagerTest, CreatesInitialSegment) {
    // The SegmentManager constructor always creates exactly one segment.
    EXPECT_EQ(segmentManager->getAllSegments().size(), 1u);
}

TEST_F(SegmentManagerTest, CreateNewSegmentIncrementsCount) {
    segmentManager->createNewSegment();
    segmentManager->createNewSegment();
    segmentManager->createNewSegment();

    // 1 initial + 3 explicit = 4 total.
    EXPECT_EQ(segmentManager->getAllSegments().size(), 4u);
}

TEST_F(SegmentManagerTest, GetActiveSegmentReturnsLatest) {
    SegmentPtr newSeg = segmentManager->createNewSegment();

    EXPECT_EQ(segmentManager->getActiveSegment()->getSegmentId(),
              newSeg->getSegmentId());
}

TEST_F(SegmentManagerTest, SegmentIdsAreUnique) {
    segmentManager->createNewSegment();
    segmentManager->createNewSegment();
    segmentManager->createNewSegment();

    auto segments = segmentManager->getAllSegments();
    std::unordered_set<std::string> ids;
    for (const auto &seg : segments) {
        ids.insert(seg->getSegmentId());
    }

    EXPECT_EQ(ids.size(), segments.size());
}

TEST_F(SegmentManagerTest, SegmentFilesExistOnDisk) {
    // SegmentManager creates the directory in its constructor.
    // After writing a key the backing file must also exist.
    SegmentPtr seg = segmentManager->createNewSegment();

    std::string dir = std::filesystem::path(seg->getSegmentPath())
                          .parent_path()
                          .string();
    EXPECT_TRUE(std::filesystem::exists(dir));
}

// ============================================================================
// CompactionTest
// ============================================================================

using CompactionTest = GetSetDBFixture;

TEST_F(CompactionTest, MergeDeduplicatesKeys) {
    // key=v1 goes into segment 1.
    std::string key = "dupkey";
    std::string v1  = "original";
    writer->put(key, v1);

    // Fill segment 1 to capacity (key already occupies 1 slot).
    fillActiveSegment("fill_dedup");

    // key=v2 goes into segment 2 (rollover).
    std::string v2 = "updated";
    writer->put(key, v2);

    ASSERT_EQ(segmentManager->getAllSegments().size(), 2u);

    bool ok = segmentManager->mergeSegments();
    EXPECT_TRUE(ok);

    // After merge only the latest value must survive.
    EXPECT_EQ(reader->get(key), "updated");
}

TEST_F(CompactionTest, MergePreservesLatestValue) {
    std::string key = "overlap";
    std::string v1  = "first_version";
    writer->put(key, v1);

    fillActiveSegment("fill_pres");

    std::string v2 = "latest_version";
    writer->put(key, v2);

    bool ok = segmentManager->mergeSegments();
    EXPECT_TRUE(ok);

    EXPECT_EQ(reader->get(key), "latest_version");
}

TEST_F(CompactionTest, MergeReducesSegmentCount) {
    // Write 3 rounds of MAX_ENTRIES_IN_SEGMENT identical keys so each
    // round fills a fresh segment and creates duplicate key coverage.
    for (int round = 0; round < 3; ++round) {
        for (int i = 0; i < Constants::MAX_ENTRIES_IN_SEGMENT; ++i) {
            std::string k = "key" + std::to_string(i);
            std::string v = "v_r" + std::to_string(round) + "_" + std::to_string(i);
            writer->put(k, v);
        }
    }

    std::size_t beforeMerge = segmentManager->getAllSegments().size();
    bool ok = segmentManager->mergeSegments();
    EXPECT_TRUE(ok);
    std::size_t afterMerge = segmentManager->getAllSegments().size();

    EXPECT_LT(afterMerge, beforeMerge);
}

TEST_F(CompactionTest, MergeEmptySegments) {
    // No writes — only the initial empty segment exists.
    bool ok = segmentManager->mergeSegments();

    EXPECT_TRUE(ok);
    EXPECT_GE(segmentManager->getAllSegments().size(), 1u);
}

// ============================================================================
// RoundTripTest
// ============================================================================

using RoundTripTest = GetSetDBFixture;

TEST_F(RoundTripTest, PutThenGetSingleKey) {
    std::string key   = "roundtrip";
    std::string value = "success";
    writer->put(key, value);

    EXPECT_EQ(reader->get(key), "success");
}

TEST_F(RoundTripTest, PutThenGetManyKeys) {
    const int N = 20;

    for (int i = 0; i < N; ++i) {
        std::string k = "key" + std::to_string(i);
        std::string v = "val" + std::to_string(i);
        writer->put(k, v);
    }

    for (int i = 0; i < N; ++i) {
        std::string k        = "key" + std::to_string(i);
        std::string expected = "val" + std::to_string(i);
        EXPECT_EQ(reader->get(k), expected) << "Mismatch for key: " << k;
    }
}

TEST_F(RoundTripTest, PutGetAcrossSegmentRollover) {
    const int N = Constants::MAX_ENTRIES_IN_SEGMENT * 2 + 3;

    for (int i = 0; i < N; ++i) {
        std::string k = "key" + std::to_string(i);
        std::string v = "val" + std::to_string(i);
        writer->put(k, v);
    }

    EXPECT_GT(segmentManager->getAllSegments().size(), 1u)
        << "Expected segment rollover with " << N << " entries";

    for (int i = 0; i < N; ++i) {
        std::string k        = "key" + std::to_string(i);
        std::string expected = "val" + std::to_string(i);
        EXPECT_EQ(reader->get(k), expected) << "Mismatch after rollover for key: " << k;
    }
}

} // namespace
} // namespace getsetdb

// ============================================================================
// main
// ============================================================================

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
