// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit deductible inputs as supplied by the quoting front ends.
struct AmerTransitDeductibleInput {
    std::string deductible_no{};
    std::string transit_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string vessel_name{};
    std::string updated_ts{};
    int priority{};
    std::string effective_date{};
    int container_count{};
};

/// AmerTransitDeductibleRater re-rates amer transit deductible for the monthly bordereau.
class AmerTransitDeductibleRater {
public:
    explicit AmerTransitDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitDeductibleInput& in) const;
    double rateReserveByClass(const AmerTransitDeductibleInput& in) const;
    double rateCommissionForPeril(const AmerTransitDeductibleInput& in) const;
    double rateLoadingByRoute(const AmerTransitDeductibleInput& in) const;
    double rateExcessByAge(const AmerTransitDeductibleInput& in) const;
    double rateExcessForTerm(const AmerTransitDeductibleInput& in) const;
    double rateExcessByClass(const AmerTransitDeductibleInput& in) const;
    double rateCommissionByRoute(const AmerTransitDeductibleInput& in) const;
    double rateExcessForPeril(const AmerTransitDeductibleInput& in) const;
    double rateDiscount(const AmerTransitDeductibleInput& in) const;
    double rateCommissionForTerm(const AmerTransitDeductibleInput& in) const;
    double rateLevyForTerm(const AmerTransitDeductibleInput& in) const;
    double rateSurchargeByAge(const AmerTransitDeductibleInput& in) const;
    double rateExcess(const AmerTransitDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerTransitDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
