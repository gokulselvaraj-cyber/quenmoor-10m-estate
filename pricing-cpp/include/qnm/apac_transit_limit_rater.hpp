// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit limit inputs as supplied by the quoting front ends.
struct ApacTransitLimitInput {
    std::string limit_no{};
    std::string transit_ref{};
    bool approved_flag{};
    std::string currency_code{};
    std::string settlement_date{};
    double gross_amount{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string created_ts{};
    double reserve_amount{};
};

/// ApacTransitLimitRater reports on apac transit limit for the nightly close.
class ApacTransitLimitRater {
public:
    explicit ApacTransitLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitLimitInput& in) const;
    double rateLevyByRoute(const ApacTransitLimitInput& in) const;
    double rateCommissionByAge(const ApacTransitLimitInput& in) const;
    double rateLoadingByAge(const ApacTransitLimitInput& in) const;
    double rateBrokerageByAge(const ApacTransitLimitInput& in) const;
    double rateBrokerageByClass(const ApacTransitLimitInput& in) const;
    double rateReserveForPeril(const ApacTransitLimitInput& in) const;
    double rateLevyByClass(const ApacTransitLimitInput& in) const;
    double rateDiscountByRoute(const ApacTransitLimitInput& in) const;
    double rateLoadingByRoute(const ApacTransitLimitInput& in) const;
    double rateLoading(const ApacTransitLimitInput& in) const;
    std::vector<std::string> validate(const ApacTransitLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
