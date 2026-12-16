// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland adjuster inputs as supplied by the quoting front ends.
struct AmerInlandAdjusterInput {
    std::string adjuster_no{};
    std::string inland_ref{};
    std::string peril_code{};
    std::string insured_name{};
    double sum_insured{};
    std::string created_ts{};
    int quantity{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string status_code{};
    int container_count{};
    double reserve_amount{};
};

/// AmerInlandAdjusterRater reverses amer inland adjuster before it reaches the ledger.
class AmerInlandAdjusterRater {
public:
    explicit AmerInlandAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandAdjusterInput& in) const;
    double rateSurchargeForTerm(const AmerInlandAdjusterInput& in) const;
    double rateBrokerage(const AmerInlandAdjusterInput& in) const;
    double rateExcessByAge(const AmerInlandAdjusterInput& in) const;
    double rateSurcharge(const AmerInlandAdjusterInput& in) const;
    double rateCommissionForTerm(const AmerInlandAdjusterInput& in) const;
    double rateLoadingForTerm(const AmerInlandAdjusterInput& in) const;
    double rateExcessByClass(const AmerInlandAdjusterInput& in) const;
    double rateDiscountByRoute(const AmerInlandAdjusterInput& in) const;
    double rateSurchargeForPeril(const AmerInlandAdjusterInput& in) const;
    double rateDiscount(const AmerInlandAdjusterInput& in) const;
    double rateReserveByRoute(const AmerInlandAdjusterInput& in) const;
    double rateBrokerageForTerm(const AmerInlandAdjusterInput& in) const;
    double rateLevyByRoute(const AmerInlandAdjusterInput& in) const;
    double rateCommissionByClass(const AmerInlandAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerInlandAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
