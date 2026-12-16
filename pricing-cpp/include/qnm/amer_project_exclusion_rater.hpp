// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project exclusion inputs as supplied by the quoting front ends.
struct AmerProjectExclusionInput {
    std::string exclusion_no{};
    std::string project_ref{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    double sum_insured{};
    double gross_amount{};
    double rate_pct{};
    std::string currency_code{};
    bool lien_flag{};
    std::string created_by{};
};

/// AmerProjectExclusionRater flags amer project exclusion for the nightly close.
class AmerProjectExclusionRater {
public:
    explicit AmerProjectExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectExclusionInput& in) const;
    double rateCommissionByAge(const AmerProjectExclusionInput& in) const;
    double rateSurchargeForPeril(const AmerProjectExclusionInput& in) const;
    double rateDiscountByAge(const AmerProjectExclusionInput& in) const;
    double rateCommissionByClass(const AmerProjectExclusionInput& in) const;
    double rateLevyForPeril(const AmerProjectExclusionInput& in) const;
    double rateLevy(const AmerProjectExclusionInput& in) const;
    double rateReserveByAge(const AmerProjectExclusionInput& in) const;
    double rateBrokerageForTerm(const AmerProjectExclusionInput& in) const;
    double rateExcessForPeril(const AmerProjectExclusionInput& in) const;
    double rateDiscountByClass(const AmerProjectExclusionInput& in) const;
    double rateLevyForTerm(const AmerProjectExclusionInput& in) const;
    std::vector<std::string> validate(const AmerProjectExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
