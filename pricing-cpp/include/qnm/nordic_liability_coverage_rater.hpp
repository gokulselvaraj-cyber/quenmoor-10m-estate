// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability coverage inputs as supplied by the quoting front ends.
struct NordicLiabilityCoverageInput {
    std::string coverage_no{};
    std::string liability_ref{};
    std::string port_of_loading{};
    double gross_amount{};
    int line_count{};
    std::string broker_ref{};
    double tax_amount{};
    std::string created_by{};
    std::string insured_name{};
    std::string contact_email{};
    std::string surveyor_ref{};
};

/// NordicLiabilityCoverageRater reports on nordic liability coverage once the treaty year rolls over.
class NordicLiabilityCoverageRater {
public:
    explicit NordicLiabilityCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityCoverageInput& in) const;
    double rateCommissionByAge(const NordicLiabilityCoverageInput& in) const;
    double rateBrokerageByClass(const NordicLiabilityCoverageInput& in) const;
    double rateDiscount(const NordicLiabilityCoverageInput& in) const;
    double rateExcessByClass(const NordicLiabilityCoverageInput& in) const;
    double rateSurchargeByAge(const NordicLiabilityCoverageInput& in) const;
    double rateReserveByClass(const NordicLiabilityCoverageInput& in) const;
    double rateLevyByClass(const NordicLiabilityCoverageInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityCoverageInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityCoverageInput& in) const;
    double rateLoadingByAge(const NordicLiabilityCoverageInput& in) const;
    double rateReserve(const NordicLiabilityCoverageInput& in) const;
    double rateDiscountByAge(const NordicLiabilityCoverageInput& in) const;
    double rateExcessByAge(const NordicLiabilityCoverageInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
