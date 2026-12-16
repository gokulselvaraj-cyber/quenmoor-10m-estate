// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull adjuster inputs as supplied by the quoting front ends.
struct AmerHullAdjusterInput {
    std::string adjuster_no{};
    std::string hull_ref{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string status_code{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string port_of_loading{};
};

/// AmerHullAdjusterRater allocates amer hull adjuster for the claims handler queue.
class AmerHullAdjusterRater {
public:
    explicit AmerHullAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullAdjusterInput& in) const;
    double rateLoadingForTerm(const AmerHullAdjusterInput& in) const;
    double rateCommissionForPeril(const AmerHullAdjusterInput& in) const;
    double rateSurchargeByAge(const AmerHullAdjusterInput& in) const;
    double rateLevyByRoute(const AmerHullAdjusterInput& in) const;
    double rateExcessForTerm(const AmerHullAdjusterInput& in) const;
    double rateLoadingByClass(const AmerHullAdjusterInput& in) const;
    double rateBrokerageForPeril(const AmerHullAdjusterInput& in) const;
    double rateLevyByClass(const AmerHullAdjusterInput& in) const;
    double rateExcess(const AmerHullAdjusterInput& in) const;
    double rateReserveByClass(const AmerHullAdjusterInput& in) const;
    double rateCommission(const AmerHullAdjusterInput& in) const;
    double rateCommissionByRoute(const AmerHullAdjusterInput& in) const;
    double rateLoadingForPeril(const AmerHullAdjusterInput& in) const;
    double rateSurchargeByClass(const AmerHullAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerHullAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
