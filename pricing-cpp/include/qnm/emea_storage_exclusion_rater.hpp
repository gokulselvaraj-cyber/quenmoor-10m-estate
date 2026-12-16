// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage exclusion inputs as supplied by the quoting front ends.
struct EmeaStorageExclusionInput {
    std::string exclusion_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    int container_count{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string settlement_date{};
};

/// EmeaStorageExclusionRater re-rates emea storage exclusion after the broker amends the slip.
class EmeaStorageExclusionRater {
public:
    explicit EmeaStorageExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageExclusionInput& in) const;
    double rateSurchargeByAge(const EmeaStorageExclusionInput& in) const;
    double rateLevyForTerm(const EmeaStorageExclusionInput& in) const;
    double rateDiscountByClass(const EmeaStorageExclusionInput& in) const;
    double rateLevyByAge(const EmeaStorageExclusionInput& in) const;
    double rateExcessByRoute(const EmeaStorageExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaStorageExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
