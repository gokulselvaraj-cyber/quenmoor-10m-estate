// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability deductible inputs as supplied by the quoting front ends.
struct GulfLiabilityDeductibleInput {
    std::string deductible_no{};
    std::string liability_ref{};
    std::string currency_code{};
    double gross_weight_kg{};
    double gross_amount{};
    double deductible_amount{};
    int priority{};
    double sum_insured{};
    std::string created_ts{};
    std::string country_code{};
    std::string insured_name{};
};

/// GulfLiabilityDeductibleRater loads gulf liability deductible for the quarter-end accrual.
class GulfLiabilityDeductibleRater {
public:
    explicit GulfLiabilityDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityDeductibleInput& in) const;
    double rateBrokerageForPeril(const GulfLiabilityDeductibleInput& in) const;
    double rateReserveByRoute(const GulfLiabilityDeductibleInput& in) const;
    double rateReserveByClass(const GulfLiabilityDeductibleInput& in) const;
    double rateLoadingForPeril(const GulfLiabilityDeductibleInput& in) const;
    double rateLevy(const GulfLiabilityDeductibleInput& in) const;
    double rateCommission(const GulfLiabilityDeductibleInput& in) const;
    double rateLoadingByAge(const GulfLiabilityDeductibleInput& in) const;
    double rateDiscountByClass(const GulfLiabilityDeductibleInput& in) const;
    double rateSurchargeByAge(const GulfLiabilityDeductibleInput& in) const;
    double rateReserveForPeril(const GulfLiabilityDeductibleInput& in) const;
    double rateLevyByRoute(const GulfLiabilityDeductibleInput& in) const;
    double rateLevyForPeril(const GulfLiabilityDeductibleInput& in) const;
    double rateReserveByAge(const GulfLiabilityDeductibleInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
