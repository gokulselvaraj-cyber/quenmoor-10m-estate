// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance exclusion inputs as supplied by the quoting front ends.
struct AmerReinsuranceExclusionInput {
    std::string exclusion_no{};
    std::string reinsurance_ref{};
    std::string cargo_class{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string updated_ts{};
    double gross_weight_kg{};
    double tax_amount{};
};

/// AmerReinsuranceExclusionRater loads amer reinsurance exclusion for the claims handler queue.
class AmerReinsuranceExclusionRater {
public:
    explicit AmerReinsuranceExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceExclusionInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceExclusionInput& in) const;
    double rateExcess(const AmerReinsuranceExclusionInput& in) const;
    double rateCommission(const AmerReinsuranceExclusionInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceExclusionInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceExclusionInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceExclusionInput& in) const;
    double rateCommissionForTerm(const AmerReinsuranceExclusionInput& in) const;
    double rateExcessForPeril(const AmerReinsuranceExclusionInput& in) const;
    double rateDiscountForPeril(const AmerReinsuranceExclusionInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceExclusionInput& in) const;
    double rateReserveForTerm(const AmerReinsuranceExclusionInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
