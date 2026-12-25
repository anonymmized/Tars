#include "../../change_detection/changes.hpp"

#include <catch2/catch_test_macros.hpp>
#include <nlohmann/json.hpp>

TEST_CASE("Identical snapshots") {
    nlohmann::json snapshot = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}}}}};
    const auto changes = compareSnapshots(snapshot, snapshot);
    REQUIRE(changes.empty());
}

TEST_CASE("Added") {
    nlohmann::json baseline = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"hash", 33199, 1, 1, 350, 2870000200}}
        }}
    };
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"hash", 33199, 1, 1, 350, 2870000200}},
            {"servers", {"hash", 44177, 2, 2, 450, 3980000300}}
        }}
    };
    const auto changes = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 1);
    REQUIRE(changes.at(0).changeType == ChangeType::Added);
    REQUIRE(changes.at(0).fullPath == "/etc/servers");
    REQUIRE_FALSE(changes.at(0).baseline_info.has_value());
    REQUIRE(changes.at(0).new_info.has_value());
}

TEST_CASE("Deleted") {
    nlohmann::json baseline = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"hash", 33199, 1, 1, 350, 2870000200}}
        }}
    };
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}}
        }}
    };
    const auto changes = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 1);
    REQUIRE(changes.at(0).changeType == ChangeType::Deleted);
    REQUIRE(changes.at(0).fullPath == "/etc/clients");
    REQUIRE(changes.at(0).baseline_info.has_value());
    REQUIRE_FALSE(changes.at(0).new_info.has_value());
}

TEST_CASE("Modified_hash") {
    nlohmann::json baseline = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"hash", 33199, 1, 1, 350, 2870000200}}
        }}
    };
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"new_hash", 33199, 1, 1, 350, 2870000200}}
        }}
    };
    const auto changes = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 1);
    REQUIRE(changes.at(0).changeType == ChangeType::Modified);
    REQUIRE(changes.at(0).baseline_info.has_value());
    REQUIRE(changes.at(0).new_info.has_value());
    REQUIRE(changes.at(0).fullPath == "/etc/clients");
    REQUIRE_FALSE(changes.at(0).baseline_info->hash == changes.at(0).new_info->hash);
    REQUIRE(changes.at(0).baseline_info->size == changes.at(0).new_info->size);
}

TEST_CASE("Modified_size") {
    nlohmann::json baseline = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"hash", 33199, 1, 1, 350, 2870000200}}
        }}
    };
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"hash", 33199, 1, 1, 400, 2870000200}}
        }}
    };
    const auto changes = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 1);
    REQUIRE(changes.at(0).changeType == ChangeType::Modified);
    REQUIRE(changes.at(0).fullPath == "/etc/clients");
    REQUIRE(changes.at(0).baseline_info.has_value());
    REQUIRE(changes.at(0).new_info.has_value());
    REQUIRE(changes.at(0).baseline_info->size != changes.at(0).new_info->size);
}

TEST_CASE("Empty_baseline") {
    nlohmann::json baseline = nlohmann::json::object();
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}}
        }}
    };
    const auto changes = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 1);
    REQUIRE(changes.at(0).changeType == ChangeType::Added);
    REQUIRE(changes.at(0).fullPath == "/etc/hosts");
    REQUIRE_FALSE(changes.at(0).baseline_info.has_value());
    REQUIRE(changes.at(0).new_info.has_value());
}

TEST_CASE("Empty_snapshot") {
    nlohmann::json baseline = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}}
        }}
    };

    nlohmann::json new_snapshot = nlohmann::json::object();
    const auto changes = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 1);
    REQUIRE(changes.at(0).changeType == ChangeType::Deleted);
    REQUIRE(changes.at(0).fullPath == "/etc/hosts");
    REQUIRE_FALSE(changes.at(0).new_info.has_value());
    REQUIRE(changes.at(0).baseline_info.has_value());
}

TEST_CASE("Multiple changes") {
    nlohmann::json baseline = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"hash", 33199, 1, 1, 400, 2870000200}}
        }}
    };
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"hosts", {"hash_new", 33188, 0, 0, 250, 1760000100}},
            {"servers", {"hash", 1234, 2, 3, 534, 234354667}}
        }}
    };
    const auto changes = compareSnapshots(baseline, new_snapshot);
    int hosts_count = 0;
    int clients_count = 0;
    int servers_count = 0;
    for (const auto& change : changes) {
        if (change.fullPath == "/etc/hosts") {
            hosts_count += 1;
            REQUIRE(change.changeType == ChangeType::Modified);
            REQUIRE(change.baseline_info.has_value());
            REQUIRE(change.new_info.has_value());
        } else if (change.fullPath == "/etc/clients") {
            clients_count += 1;
            REQUIRE(change.changeType == ChangeType::Deleted);
            REQUIRE(change.baseline_info.has_value());
            REQUIRE_FALSE(change.new_info.has_value());
        } else if (change.fullPath == "/etc/servers") {
            servers_count += 1;
            REQUIRE(change.changeType == ChangeType::Added);
            REQUIRE(change.new_info.has_value());
            REQUIRE_FALSE(change.baseline_info.has_value());
        }
    }
    REQUIRE(changes.size() == 3);
    REQUIRE(hosts_count == 1);
    REQUIRE(clients_count == 1);
    REQUIRE(servers_count == 1);
}

TEST_CASE("Double call") {
    nlohmann::json baseline = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"hash", 33199, 1, 1, 350, 2870000200}}
        }}
    };
    nlohmann::json baseline_copy = baseline;
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 250, 1760000100}},
            {"clients", {"hash", 33199, 1, 1, 400, 2870000200}}
        }}
    };
    nlohmann::json new_snapshot_copy = new_snapshot;
    const auto changes = compareSnapshots(baseline, new_snapshot);
    const auto changes_copy = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 1);
    REQUIRE(changes_copy.size() == 1);
    REQUIRE(changes.size() == changes_copy.size());
    REQUIRE(changes.at(0).fullPath == changes_copy.at(0).fullPath);
    REQUIRE(changes.at(0).changeType == changes_copy.at(0).changeType);
    REQUIRE(baseline == baseline_copy);
    REQUIRE(new_snapshot == new_snapshot_copy);
}

TEST_CASE("Different directories") {
    nlohmann::json baseline = {
        {"/etc", {
            {"config", {"hash", 33188, 0, 0, 250, 1760000100}}
        }},
        {"/home", {
            {"config", {"hash", 33188, 0, 0, 250, 1760000100}}
        }}
    };
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"config", {"hash", 33188, 0, 0, 250, 1760000100}}
        }},
        {"/home", {
            {"config", {"hash_new", 33188, 0, 0, 250, 1760000100}},
        }}
    };
    const auto changes = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 1);
    REQUIRE(changes.at(0).changeType == ChangeType::Modified);
    REQUIRE(changes.at(0).fullPath == "/home/config");
}

TEST_CASE("64bit size") {
    nlohmann::json baseline = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 5'000'000'000LL, 1760000100}}
        }}
    };
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 5'000'000'001LL, 1760000100}}
        }}
    };
    const auto changes = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 1);
    REQUIRE(changes.at(0).changeType == ChangeType::Modified);
    REQUIRE(changes.at(0).fullPath == "/etc/hosts");
    REQUIRE(changes.at(0).baseline_info.has_value());
    REQUIRE(changes.at(0).new_info.has_value());
    REQUIRE(changes.at(0).baseline_info->size != changes.at(0).new_info->size);
    REQUIRE(changes.at(0).baseline_info->size == 5'000'000'000LL);
    REQUIRE(changes.at(0).new_info->size == 5'000'000'001LL);
}

TEST_CASE("Catch2 falling test") {
    nlohmann::json baseline = {
        {"/etc", {
            {"hosts", {"hash", 33188, 0, 0, 5'000'000'000LL, 1760000100}}
        }}
    };
    nlohmann::json new_snapshot = {
        {"/etc", {
            {"hosts", {"hash", 44299, 0, 0, 5'000'000'000LL, 1760000100}}
        }}
    };
    const auto changes = compareSnapshots(baseline, new_snapshot);
    REQUIRE(changes.size() == 2);
}
