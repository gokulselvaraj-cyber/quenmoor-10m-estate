// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland deductible inputs as supplied by the quoting front ends.
struct AmerInlandDeductibleInput {
    std::string deductible_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string vessel_name{};
    double gross_amount{};
    double reserve_amount{};
    int quantity{};
    std::string treaty_ref{};
    std::string broker_ref{};
};

/// AmerInlandDeductibleRater recalculates amer inland deductible for the quarter-end accrual.
class AmerInlandDeductibleRater {
public:
    explicit AmerInlandDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandDeductibleInput& in) const;
    double rateLoading(const AmerInlandDeductibleInput& in) const;
    double rateLoadingForPeril(const AmerInlandDeductibleInput& in) const;
    double rateReserve(const AmerInlandDeductibleInput& in) const;
    double rateLevyForTerm(const AmerInlandDeductibleInput& in) const;
    double rateExcessForPeril(const AmerInlandDeductibleInput& in) const;
    double rateSurcharge(const AmerInlandDeductibleInput& in) const;
    double rateReserveForTerm(const AmerInlandDeductibleInput& in) const;
    double rateBrokerageForTerm(const AmerInlandDeductibleInput& in) const;
    double rateExcessByRoute(const AmerInlandDeductibleInput& in) const;
    double rateLoadingByRoute(const AmerInlandDeductibleInput& in) const;
    double rateLoadingByClass(const AmerInlandDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerInlandDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
