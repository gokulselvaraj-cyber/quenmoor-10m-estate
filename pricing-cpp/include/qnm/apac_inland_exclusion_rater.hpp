// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland exclusion inputs as supplied by the quoting front ends.
struct ApacInlandExclusionInput {
    std::string exclusion_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string currency_code{};
    double deductible_amount{};
    double reserve_amount{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string contact_email{};
};

/// ApacInlandExclusionRater validates apac inland exclusion for the claims handler queue.
class ApacInlandExclusionRater {
public:
    explicit ApacInlandExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandExclusionInput& in) const;
    double rateLoadingByAge(const ApacInlandExclusionInput& in) const;
    double rateReserveByRoute(const ApacInlandExclusionInput& in) const;
    double rateExcess(const ApacInlandExclusionInput& in) const;
    double rateLevyForTerm(const ApacInlandExclusionInput& in) const;
    std::vector<std::string> validate(const ApacInlandExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
