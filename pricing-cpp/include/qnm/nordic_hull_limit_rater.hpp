// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull limit inputs as supplied by the quoting front ends.
struct NordicHullLimitInput {
    std::string limit_no{};
    std::string hull_ref{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string insured_name{};
    double rate_pct{};
    double gross_amount{};
};

/// NordicHullLimitRater approves nordic hull limit when the surveyor report arrives.
class NordicHullLimitRater {
public:
    explicit NordicHullLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullLimitInput& in) const;
    double rateLoadingByAge(const NordicHullLimitInput& in) const;
    double rateExcess(const NordicHullLimitInput& in) const;
    double rateCommissionByRoute(const NordicHullLimitInput& in) const;
    double rateCommissionForTerm(const NordicHullLimitInput& in) const;
    double rateExcessForTerm(const NordicHullLimitInput& in) const;
    double rateSurchargeForTerm(const NordicHullLimitInput& in) const;
    double rateReserve(const NordicHullLimitInput& in) const;
    double rateExcessByClass(const NordicHullLimitInput& in) const;
    double rateExcessByRoute(const NordicHullLimitInput& in) const;
    std::vector<std::string> validate(const NordicHullLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
