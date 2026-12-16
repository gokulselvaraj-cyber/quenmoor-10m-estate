// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet deductible inputs as supplied by the quoting front ends.
struct AmerFleetDeductibleInput {
    std::string deductible_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string peril_code{};
};

/// AmerFleetDeductibleRater enriches amer fleet deductible after the broker amends the slip.
class AmerFleetDeductibleRater {
public:
    explicit AmerFleetDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetDeductibleInput& in) const;
    double rateDiscountByClass(const AmerFleetDeductibleInput& in) const;
    double rateDiscount(const AmerFleetDeductibleInput& in) const;
    double rateCommissionByRoute(const AmerFleetDeductibleInput& in) const;
    double rateLoadingByAge(const AmerFleetDeductibleInput& in) const;
    double rateBrokerageByAge(const AmerFleetDeductibleInput& in) const;
    double rateCommissionForTerm(const AmerFleetDeductibleInput& in) const;
    double rateSurcharge(const AmerFleetDeductibleInput& in) const;
    double rateExcess(const AmerFleetDeductibleInput& in) const;
    double rateReserveByAge(const AmerFleetDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerFleetDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
