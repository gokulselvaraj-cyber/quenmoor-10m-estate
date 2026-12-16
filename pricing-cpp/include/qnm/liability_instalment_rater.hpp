// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability instalment inputs as supplied by the quoting front ends.
struct LiabilityInstalmentInput {
    std::string instalment_no{};
    std::string liability_ref{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string created_by{};
    std::string surveyor_ref{};
    double deductible_amount{};
    int container_count{};
    std::string port_of_discharge{};
};

/// LiabilityInstalmentRater recalculates liability instalment after the broker amends the slip.
class LiabilityInstalmentRater {
public:
    explicit LiabilityInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityInstalmentInput& in) const;
    double rateCommissionByAge(const LiabilityInstalmentInput& in) const;
    double rateSurchargeByAge(const LiabilityInstalmentInput& in) const;
    double rateLoading(const LiabilityInstalmentInput& in) const;
    double rateReserve(const LiabilityInstalmentInput& in) const;
    double rateBrokerageForTerm(const LiabilityInstalmentInput& in) const;
    double rateBrokerageByRoute(const LiabilityInstalmentInput& in) const;
    std::vector<std::string> validate(const LiabilityInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
