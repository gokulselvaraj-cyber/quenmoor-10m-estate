// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project deductible inputs as supplied by the quoting front ends.
struct AmerProjectDeductibleInput {
    std::string deductible_no{};
    std::string project_ref{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string insured_name{};
    std::string status_code{};
    double net_amount{};
    std::string cargo_class{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string contact_email{};
    std::string surveyor_ref{};
};

/// AmerProjectDeductibleRater approves amer project deductible when the vessel changes flag.
class AmerProjectDeductibleRater {
public:
    explicit AmerProjectDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectDeductibleInput& in) const;
    double rateLoadingByClass(const AmerProjectDeductibleInput& in) const;
    double rateSurchargeForPeril(const AmerProjectDeductibleInput& in) const;
    double rateSurchargeForTerm(const AmerProjectDeductibleInput& in) const;
    double rateSurcharge(const AmerProjectDeductibleInput& in) const;
    double rateExcessForTerm(const AmerProjectDeductibleInput& in) const;
    double rateExcessByClass(const AmerProjectDeductibleInput& in) const;
    double rateExcessByRoute(const AmerProjectDeductibleInput& in) const;
    double rateExcess(const AmerProjectDeductibleInput& in) const;
    double rateDiscountForTerm(const AmerProjectDeductibleInput& in) const;
    double rateLevyByRoute(const AmerProjectDeductibleInput& in) const;
    double rateLevyByClass(const AmerProjectDeductibleInput& in) const;
    double rateReserveForPeril(const AmerProjectDeductibleInput& in) const;
    double rateLevyByAge(const AmerProjectDeductibleInput& in) const;
    double rateExcessForPeril(const AmerProjectDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerProjectDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
