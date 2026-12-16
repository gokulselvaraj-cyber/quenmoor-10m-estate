// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance accumulation inputs as supplied by the quoting front ends.
struct AmerReinsuranceAccumulationInput {
    std::string accumulation_no{};
    std::string reinsurance_ref{};
    int line_count{};
    std::string contact_email{};
    bool approved_flag{};
    std::string effective_date{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string country_code{};
    std::string created_by{};
    double deductible_amount{};
    std::string remarks{};
};

/// AmerReinsuranceAccumulationRater loads amer reinsurance accumulation once the treaty year rolls over.
class AmerReinsuranceAccumulationRater {
public:
    explicit AmerReinsuranceAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceAccumulationInput& in) const;
    double rateDiscountForPeril(const AmerReinsuranceAccumulationInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceAccumulationInput& in) const;
    double rateCommissionForTerm(const AmerReinsuranceAccumulationInput& in) const;
    double rateLoadingByRoute(const AmerReinsuranceAccumulationInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceAccumulationInput& in) const;
    double rateDiscount(const AmerReinsuranceAccumulationInput& in) const;
    double rateCommissionByClass(const AmerReinsuranceAccumulationInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceAccumulationInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceAccumulationInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceAccumulationInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceAccumulationInput& in) const;
    double rateBrokerageByClass(const AmerReinsuranceAccumulationInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
