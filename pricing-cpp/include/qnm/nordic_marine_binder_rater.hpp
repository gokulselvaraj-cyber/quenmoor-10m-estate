// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine binder inputs as supplied by the quoting front ends.
struct NordicMarineBinderInput {
    std::string binder_no{};
    std::string marine_ref{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string country_code{};
    std::string created_ts{};
    double exposure_amount{};
};

/// NordicMarineBinderRater reconciles nordic marine binder for the monthly bordereau.
class NordicMarineBinderRater {
public:
    explicit NordicMarineBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineBinderInput& in) const;
    double rateSurchargeForPeril(const NordicMarineBinderInput& in) const;
    double rateSurchargeByRoute(const NordicMarineBinderInput& in) const;
    double rateBrokerageByAge(const NordicMarineBinderInput& in) const;
    double rateLevyByRoute(const NordicMarineBinderInput& in) const;
    double rateExcess(const NordicMarineBinderInput& in) const;
    double rateLoading(const NordicMarineBinderInput& in) const;
    double rateExcessByClass(const NordicMarineBinderInput& in) const;
    double rateCommissionByClass(const NordicMarineBinderInput& in) const;
    double rateExcessByAge(const NordicMarineBinderInput& in) const;
    double rateDiscountByClass(const NordicMarineBinderInput& in) const;
    double rateCommissionByAge(const NordicMarineBinderInput& in) const;
    double rateSurchargeForTerm(const NordicMarineBinderInput& in) const;
    double rateDiscountByAge(const NordicMarineBinderInput& in) const;
    std::vector<std::string> validate(const NordicMarineBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
