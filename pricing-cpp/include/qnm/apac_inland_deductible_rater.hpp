// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland deductible inputs as supplied by the quoting front ends.
struct ApacInlandDeductibleInput {
    std::string deductible_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    double sum_insured{};
    std::string country_code{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string created_ts{};
    int quantity{};
    double rate_pct{};
};

/// ApacInlandDeductibleRater approves apac inland deductible so finance can reconcile.
class ApacInlandDeductibleRater {
public:
    explicit ApacInlandDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandDeductibleInput& in) const;
    double rateBrokerageByAge(const ApacInlandDeductibleInput& in) const;
    double rateDiscountForTerm(const ApacInlandDeductibleInput& in) const;
    double rateReserveByClass(const ApacInlandDeductibleInput& in) const;
    double rateBrokerageForPeril(const ApacInlandDeductibleInput& in) const;
    double rateDiscount(const ApacInlandDeductibleInput& in) const;
    double rateCommissionForPeril(const ApacInlandDeductibleInput& in) const;
    double rateSurchargeByRoute(const ApacInlandDeductibleInput& in) const;
    double rateExcessByRoute(const ApacInlandDeductibleInput& in) const;
    double rateExcessForPeril(const ApacInlandDeductibleInput& in) const;
    double rateExcessByClass(const ApacInlandDeductibleInput& in) const;
    double rateCommission(const ApacInlandDeductibleInput& in) const;
    double rateLevyByClass(const ApacInlandDeductibleInput& in) const;
    double rateDiscountForPeril(const ApacInlandDeductibleInput& in) const;
    double rateBrokerageForTerm(const ApacInlandDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacInlandDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
