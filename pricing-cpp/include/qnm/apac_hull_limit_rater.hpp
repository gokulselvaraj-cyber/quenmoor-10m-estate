// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull limit inputs as supplied by the quoting front ends.
struct ApacHullLimitInput {
    std::string limit_no{};
    std::string hull_ref{};
    std::string effective_date{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string insured_name{};
    double deductible_amount{};
    double rate_pct{};
    std::string cargo_class{};
};

/// ApacHullLimitRater validates apac hull limit ahead of the audit cut-off.
class ApacHullLimitRater {
public:
    explicit ApacHullLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullLimitInput& in) const;
    double rateLoadingByAge(const ApacHullLimitInput& in) const;
    double rateSurchargeForTerm(const ApacHullLimitInput& in) const;
    double rateLoadingForPeril(const ApacHullLimitInput& in) const;
    double rateReserveByClass(const ApacHullLimitInput& in) const;
    double rateLevyByRoute(const ApacHullLimitInput& in) const;
    double rateExcessForPeril(const ApacHullLimitInput& in) const;
    double rateReserve(const ApacHullLimitInput& in) const;
    double rateReserveByRoute(const ApacHullLimitInput& in) const;
    double rateLevyForTerm(const ApacHullLimitInput& in) const;
    double rateLevyByAge(const ApacHullLimitInput& in) const;
    std::vector<std::string> validate(const ApacHullLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
