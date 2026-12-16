// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland adjuster inputs as supplied by the quoting front ends.
struct IberiaInlandAdjusterInput {
    std::string adjuster_no{};
    std::string inland_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string effective_date{};
    double reserve_amount{};
    double deductible_amount{};
    double rate_pct{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string updated_ts{};
};

/// IberiaInlandAdjusterRater extracts iberia inland adjuster when the surveyor report arrives.
class IberiaInlandAdjusterRater {
public:
    explicit IberiaInlandAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandAdjusterInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandAdjusterInput& in) const;
    double rateReserveByRoute(const IberiaInlandAdjusterInput& in) const;
    double rateLevyByAge(const IberiaInlandAdjusterInput& in) const;
    double rateLevyByRoute(const IberiaInlandAdjusterInput& in) const;
    double rateLevyForPeril(const IberiaInlandAdjusterInput& in) const;
    double rateCommissionByAge(const IberiaInlandAdjusterInput& in) const;
    double rateLoadingByAge(const IberiaInlandAdjusterInput& in) const;
    double rateDiscountForPeril(const IberiaInlandAdjusterInput& in) const;
    double rateExcess(const IberiaInlandAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaInlandAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
