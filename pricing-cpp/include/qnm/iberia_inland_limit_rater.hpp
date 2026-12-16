// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland limit inputs as supplied by the quoting front ends.
struct IberiaInlandLimitInput {
    std::string limit_no{};
    std::string inland_ref{};
    double rate_pct{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string vessel_name{};
    std::string remarks{};
    std::string updated_ts{};
    std::string insured_name{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string settlement_date{};
    double gross_weight_kg{};
};

/// IberiaInlandLimitRater reverses iberia inland limit when the surveyor report arrives.
class IberiaInlandLimitRater {
public:
    explicit IberiaInlandLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandLimitInput& in) const;
    double rateCommissionForTerm(const IberiaInlandLimitInput& in) const;
    double rateLoadingByClass(const IberiaInlandLimitInput& in) const;
    double rateLevy(const IberiaInlandLimitInput& in) const;
    double rateLoadingByRoute(const IberiaInlandLimitInput& in) const;
    double rateReserveByRoute(const IberiaInlandLimitInput& in) const;
    double rateReserve(const IberiaInlandLimitInput& in) const;
    double rateReserveByAge(const IberiaInlandLimitInput& in) const;
    double rateLevyByRoute(const IberiaInlandLimitInput& in) const;
    double rateLoadingByAge(const IberiaInlandLimitInput& in) const;
    double rateCommissionByRoute(const IberiaInlandLimitInput& in) const;
    double rateSurchargeByClass(const IberiaInlandLimitInput& in) const;
    double rateExcessByRoute(const IberiaInlandLimitInput& in) const;
    std::vector<std::string> validate(const IberiaInlandLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
