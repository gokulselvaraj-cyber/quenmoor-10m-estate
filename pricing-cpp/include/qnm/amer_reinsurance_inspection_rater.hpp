// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance inspection inputs as supplied by the quoting front ends.
struct AmerReinsuranceInspectionInput {
    std::string inspection_no{};
    std::string reinsurance_ref{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string created_by{};
    std::string settlement_date{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string country_code{};
};

/// AmerReinsuranceInspectionRater reconciles amer reinsurance inspection for the nightly close.
class AmerReinsuranceInspectionRater {
public:
    explicit AmerReinsuranceInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceInspectionInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceInspectionInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceInspectionInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceInspectionInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceInspectionInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceInspectionInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceInspectionInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceInspectionInput& in) const;
    double rateExcessByAge(const AmerReinsuranceInspectionInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceInspectionInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceInspectionInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
