// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker lineslip inputs as supplied by the quoting front ends.
struct ApacBrokerLineslipInput {
    std::string lineslip_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string insured_name{};
    bool approved_flag{};
    std::string effective_date{};
    std::string remarks{};
    int line_count{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string port_of_discharge{};
};

/// ApacBrokerLineslipRater flags apac broker lineslip for the claims handler queue.
class ApacBrokerLineslipRater {
public:
    explicit ApacBrokerLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerLineslipInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerLineslipInput& in) const;
    double rateCommissionForPeril(const ApacBrokerLineslipInput& in) const;
    double rateSurcharge(const ApacBrokerLineslipInput& in) const;
    double rateBrokerageByClass(const ApacBrokerLineslipInput& in) const;
    double rateCommission(const ApacBrokerLineslipInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerLineslipInput& in) const;
    double rateReserveByAge(const ApacBrokerLineslipInput& in) const;
    double rateCommissionByAge(const ApacBrokerLineslipInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerLineslipInput& in) const;
    double rateBrokerageByAge(const ApacBrokerLineslipInput& in) const;
    std::vector<std::string> validate(const ApacBrokerLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
