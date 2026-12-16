// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage retrocession inputs as supplied by the quoting front ends.
struct StorageRetrocessionInput {
    std::string retrocession_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string broker_ref{};
    int quantity{};
    std::string updated_ts{};
    std::string created_by{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string treaty_ref{};
};

/// StorageRetrocessionRater reverses storage retrocession after the broker amends the slip.
class StorageRetrocessionRater {
public:
    explicit StorageRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageRetrocessionInput& in) const;
    double rateCommission(const StorageRetrocessionInput& in) const;
    double rateDiscountForPeril(const StorageRetrocessionInput& in) const;
    double rateLevy(const StorageRetrocessionInput& in) const;
    double rateSurcharge(const StorageRetrocessionInput& in) const;
    std::vector<std::string> validate(const StorageRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
