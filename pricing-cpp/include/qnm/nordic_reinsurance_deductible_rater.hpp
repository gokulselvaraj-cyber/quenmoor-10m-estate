// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance deductible inputs as supplied by the quoting front ends.
struct NordicReinsuranceDeductibleInput {
    std::string deductible_no{};
    std::string reinsurance_ref{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string expiry_date{};
    int line_count{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string vessel_name{};
    double deductible_amount{};
};

/// NordicReinsuranceDeductibleRater enriches nordic reinsurance deductible for the quarter-end accrual.
class NordicReinsuranceDeductibleRater {
public:
    explicit NordicReinsuranceDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceDeductibleInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceDeductibleInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceDeductibleInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceDeductibleInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceDeductibleInput& in) const;
    double rateSurcharge(const NordicReinsuranceDeductibleInput& in) const;
    double rateDiscount(const NordicReinsuranceDeductibleInput& in) const;
    double rateExcessForPeril(const NordicReinsuranceDeductibleInput& in) const;
    double rateLoadingByClass(const NordicReinsuranceDeductibleInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceDeductibleInput& in) const;
    double rateDiscountForTerm(const NordicReinsuranceDeductibleInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceDeductibleInput& in) const;
    double rateExcessByAge(const NordicReinsuranceDeductibleInput& in) const;
    double rateCommission(const NordicReinsuranceDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
