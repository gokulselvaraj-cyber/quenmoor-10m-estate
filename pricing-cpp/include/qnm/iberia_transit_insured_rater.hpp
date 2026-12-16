// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit insured inputs as supplied by the quoting front ends.
struct IberiaTransitInsuredInput {
    std::string insured_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string created_ts{};
    double rate_pct{};
    double deductible_amount{};
    std::string updated_ts{};
    double sum_insured{};
};

/// IberiaTransitInsuredRater validates iberia transit insured after the broker amends the slip.
class IberiaTransitInsuredRater {
public:
    explicit IberiaTransitInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitInsuredInput& in) const;
    double rateLevyByRoute(const IberiaTransitInsuredInput& in) const;
    double rateCommissionForTerm(const IberiaTransitInsuredInput& in) const;
    double rateDiscountByClass(const IberiaTransitInsuredInput& in) const;
    double rateCommissionByClass(const IberiaTransitInsuredInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitInsuredInput& in) const;
    double rateCommissionByRoute(const IberiaTransitInsuredInput& in) const;
    double rateExcessForTerm(const IberiaTransitInsuredInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitInsuredInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitInsuredInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitInsuredInput& in) const;
    double rateExcess(const IberiaTransitInsuredInput& in) const;
    double rateLoadingByRoute(const IberiaTransitInsuredInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitInsuredInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitInsuredInput& in) const;
    std::vector<std::string> validate(const IberiaTransitInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
