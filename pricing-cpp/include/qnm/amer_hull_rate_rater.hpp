// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull rate inputs as supplied by the quoting front ends.
struct AmerHullRateInput {
    std::string rate_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string vessel_name{};
    double gross_amount{};
    std::string remarks{};
    bool approved_flag{};
    std::string voyage_ref{};
    double net_amount{};
    std::string broker_ref{};
    std::string created_ts{};
};

/// AmerHullRateRater screens amer hull rate for the quarter-end accrual.
class AmerHullRateRater {
public:
    explicit AmerHullRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullRateInput& in) const;
    double rateCommissionByAge(const AmerHullRateInput& in) const;
    double rateBrokerage(const AmerHullRateInput& in) const;
    double rateBrokerageForPeril(const AmerHullRateInput& in) const;
    double rateLevyByRoute(const AmerHullRateInput& in) const;
    double rateReserveByRoute(const AmerHullRateInput& in) const;
    double rateReserve(const AmerHullRateInput& in) const;
    double rateExcessByRoute(const AmerHullRateInput& in) const;
    std::vector<std::string> validate(const AmerHullRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
