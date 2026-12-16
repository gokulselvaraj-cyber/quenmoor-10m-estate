// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine exclusion inputs as supplied by the quoting front ends.
struct ApacMarineExclusionInput {
    std::string exclusion_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string status_code{};
    double deductible_amount{};
    double rate_pct{};
    std::string port_of_discharge{};
};

/// ApacMarineExclusionRater re-rates apac marine exclusion when the surveyor report arrives.
class ApacMarineExclusionRater {
public:
    explicit ApacMarineExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineExclusionInput& in) const;
    double rateSurchargeForTerm(const ApacMarineExclusionInput& in) const;
    double rateReserveByAge(const ApacMarineExclusionInput& in) const;
    double rateReserveForTerm(const ApacMarineExclusionInput& in) const;
    double rateExcessForTerm(const ApacMarineExclusionInput& in) const;
    double rateLevyForPeril(const ApacMarineExclusionInput& in) const;
    double rateBrokerageByClass(const ApacMarineExclusionInput& in) const;
    double rateDiscount(const ApacMarineExclusionInput& in) const;
    double rateDiscountByRoute(const ApacMarineExclusionInput& in) const;
    double rateCommission(const ApacMarineExclusionInput& in) const;
    double rateBrokerageForPeril(const ApacMarineExclusionInput& in) const;
    double rateExcessForPeril(const ApacMarineExclusionInput& in) const;
    double rateLoadingByRoute(const ApacMarineExclusionInput& in) const;
    double rateReserveForPeril(const ApacMarineExclusionInput& in) const;
    std::vector<std::string> validate(const ApacMarineExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
