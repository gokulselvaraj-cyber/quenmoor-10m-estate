// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project allocation inputs as supplied by the quoting front ends.
struct NordicProjectAllocationInput {
    std::string allocation_no{};
    std::string project_ref{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string created_by{};
    int quantity{};
    double gross_amount{};
    std::string created_ts{};
    std::string currency_code{};
    double rate_pct{};
    std::string contact_email{};
    double deductible_amount{};
};

/// NordicProjectAllocationRater enriches nordic project allocation for the monthly bordereau.
class NordicProjectAllocationRater {
public:
    explicit NordicProjectAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectAllocationInput& in) const;
    double rateDiscount(const NordicProjectAllocationInput& in) const;
    double rateExcessByRoute(const NordicProjectAllocationInput& in) const;
    double rateExcessByClass(const NordicProjectAllocationInput& in) const;
    double rateLoading(const NordicProjectAllocationInput& in) const;
    double rateDiscountByRoute(const NordicProjectAllocationInput& in) const;
    double rateSurchargeForPeril(const NordicProjectAllocationInput& in) const;
    double rateBrokerageByAge(const NordicProjectAllocationInput& in) const;
    double rateLevy(const NordicProjectAllocationInput& in) const;
    double rateCommissionByRoute(const NordicProjectAllocationInput& in) const;
    double rateExcessForPeril(const NordicProjectAllocationInput& in) const;
    double rateBrokerageByRoute(const NordicProjectAllocationInput& in) const;
    double rateDiscountForTerm(const NordicProjectAllocationInput& in) const;
    std::vector<std::string> validate(const NordicProjectAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
