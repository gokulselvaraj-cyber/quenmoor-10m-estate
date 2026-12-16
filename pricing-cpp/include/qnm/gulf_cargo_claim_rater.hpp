// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo claim inputs as supplied by the quoting front ends.
struct GulfCargoClaimInput {
    std::string claim_no{};
    std::string cargo_ref{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string created_ts{};
    std::string expiry_date{};
};

/// GulfCargoClaimRater approves gulf cargo claim for the nightly close.
class GulfCargoClaimRater {
public:
    explicit GulfCargoClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoClaimInput& in) const;
    double rateLoadingForPeril(const GulfCargoClaimInput& in) const;
    double rateLevyForTerm(const GulfCargoClaimInput& in) const;
    double rateBrokerageByAge(const GulfCargoClaimInput& in) const;
    double rateDiscountForPeril(const GulfCargoClaimInput& in) const;
    double rateReserveByClass(const GulfCargoClaimInput& in) const;
    std::vector<std::string> validate(const GulfCargoClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
