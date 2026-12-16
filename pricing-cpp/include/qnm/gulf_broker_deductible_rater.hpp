// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker deductible inputs as supplied by the quoting front ends.
struct GulfBrokerDeductibleInput {
    std::string deductible_no{};
    std::string broker_ref{};
    double tax_amount{};
    int line_count{};
    double gross_weight_kg{};
    double rate_pct{};
    double sum_insured{};
    std::string country_code{};
    bool cancelled_flag{};
};

/// GulfBrokerDeductibleRater posts gulf broker deductible after the broker amends the slip.
class GulfBrokerDeductibleRater {
public:
    explicit GulfBrokerDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerDeductibleInput& in) const;
    double rateCommissionByAge(const GulfBrokerDeductibleInput& in) const;
    double rateDiscountForTerm(const GulfBrokerDeductibleInput& in) const;
    double rateDiscount(const GulfBrokerDeductibleInput& in) const;
    double rateCommissionByRoute(const GulfBrokerDeductibleInput& in) const;
    double rateCommissionForPeril(const GulfBrokerDeductibleInput& in) const;
    double rateExcessForPeril(const GulfBrokerDeductibleInput& in) const;
    double rateLevy(const GulfBrokerDeductibleInput& in) const;
    double rateLevyForTerm(const GulfBrokerDeductibleInput& in) const;
    double rateBrokerageForPeril(const GulfBrokerDeductibleInput& in) const;
    double rateBrokerageByRoute(const GulfBrokerDeductibleInput& in) const;
    double rateLevyByRoute(const GulfBrokerDeductibleInput& in) const;
    double rateLoadingForPeril(const GulfBrokerDeductibleInput& in) const;
    double rateSurcharge(const GulfBrokerDeductibleInput& in) const;
    std::vector<std::string> validate(const GulfBrokerDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
