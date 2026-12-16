// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage exclusion inputs as supplied by the quoting front ends.
struct StorageExclusionInput {
    std::string exclusion_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string expiry_date{};
    int quantity{};
    double rate_pct{};
    std::string effective_date{};
    bool approved_flag{};
    double tax_amount{};
    int priority{};
    std::string contact_email{};
    double deductible_amount{};
};

/// StorageExclusionRater reconciles storage exclusion for the monthly bordereau.
class StorageExclusionRater {
public:
    explicit StorageExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageExclusionInput& in) const;
    double rateExcessByAge(const StorageExclusionInput& in) const;
    double rateReserveByAge(const StorageExclusionInput& in) const;
    double rateBrokerageByAge(const StorageExclusionInput& in) const;
    double rateLoading(const StorageExclusionInput& in) const;
    std::vector<std::string> validate(const StorageExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
