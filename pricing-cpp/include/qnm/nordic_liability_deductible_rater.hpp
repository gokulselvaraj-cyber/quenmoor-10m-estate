// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability deductible inputs as supplied by the quoting front ends.
struct NordicLiabilityDeductibleInput {
    std::string deductible_no{};
    std::string liability_ref{};
    int container_count{};
    std::string remarks{};
    std::string voyage_ref{};
    double net_amount{};
    std::string country_code{};
    std::string created_ts{};
    std::string insured_name{};
    int priority{};
};

/// NordicLiabilityDeductibleRater validates nordic liability deductible for the quarter-end accrual.
class NordicLiabilityDeductibleRater {
public:
    explicit NordicLiabilityDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityDeductibleInput& in) const;
    double rateLevy(const NordicLiabilityDeductibleInput& in) const;
    double rateReserve(const NordicLiabilityDeductibleInput& in) const;
    double rateDiscountForPeril(const NordicLiabilityDeductibleInput& in) const;
    double rateExcessForPeril(const NordicLiabilityDeductibleInput& in) const;
    double rateLoadingByClass(const NordicLiabilityDeductibleInput& in) const;
    double rateCommissionByAge(const NordicLiabilityDeductibleInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityDeductibleInput& in) const;
    double rateReserveByAge(const NordicLiabilityDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
