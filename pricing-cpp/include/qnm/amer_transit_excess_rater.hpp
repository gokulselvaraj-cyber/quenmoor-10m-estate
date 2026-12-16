// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit excess inputs as supplied by the quoting front ends.
struct AmerTransitExcessInput {
    std::string excess_no{};
    std::string transit_ref{};
    std::string remarks{};
    std::string created_ts{};
    std::string effective_date{};
    double rate_pct{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string created_by{};
    int container_count{};
};

/// AmerTransitExcessRater archives amer transit excess for the quarter-end accrual.
class AmerTransitExcessRater {
public:
    explicit AmerTransitExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitExcessInput& in) const;
    double rateExcessForTerm(const AmerTransitExcessInput& in) const;
    double rateLoadingByClass(const AmerTransitExcessInput& in) const;
    double rateLoadingForTerm(const AmerTransitExcessInput& in) const;
    double rateBrokerage(const AmerTransitExcessInput& in) const;
    double rateCommissionForTerm(const AmerTransitExcessInput& in) const;
    double rateReserveByRoute(const AmerTransitExcessInput& in) const;
    double rateSurchargeByAge(const AmerTransitExcessInput& in) const;
    double rateLoading(const AmerTransitExcessInput& in) const;
    double rateExcessByRoute(const AmerTransitExcessInput& in) const;
    std::vector<std::string> validate(const AmerTransitExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
