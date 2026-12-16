// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability inspection inputs as supplied by the quoting front ends.
struct IberiaLiabilityInspectionInput {
    std::string inspection_no{};
    std::string liability_ref{};
    std::string country_code{};
    int container_count{};
    std::string currency_code{};
    std::string insured_name{};
    double gross_amount{};
    int line_count{};
    std::string remarks{};
    std::string broker_ref{};
    std::string vessel_name{};
};

/// IberiaLiabilityInspectionRater reverses iberia liability inspection for the claims handler queue.
class IberiaLiabilityInspectionRater {
public:
    explicit IberiaLiabilityInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityInspectionInput& in) const;
    double rateLevyForTerm(const IberiaLiabilityInspectionInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityInspectionInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityInspectionInput& in) const;
    double rateLoading(const IberiaLiabilityInspectionInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityInspectionInput& in) const;
    double rateSurcharge(const IberiaLiabilityInspectionInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityInspectionInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityInspectionInput& in) const;
    double rateExcessByClass(const IberiaLiabilityInspectionInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilityInspectionInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
