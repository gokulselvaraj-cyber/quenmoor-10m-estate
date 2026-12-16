// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker lineslip inputs as supplied by the quoting front ends.
struct IberiaBrokerLineslipInput {
    std::string lineslip_no{};
    std::string broker_ref{};
    double sum_insured{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string expiry_date{};
};

/// IberiaBrokerLineslipRater allocates iberia broker lineslip after the broker amends the slip.
class IberiaBrokerLineslipRater {
public:
    explicit IberiaBrokerLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerLineslipInput& in) const;
    double rateDiscountByRoute(const IberiaBrokerLineslipInput& in) const;
    double rateReserveForTerm(const IberiaBrokerLineslipInput& in) const;
    double rateExcessForTerm(const IberiaBrokerLineslipInput& in) const;
    double rateCommissionByAge(const IberiaBrokerLineslipInput& in) const;
    double rateBrokerageByRoute(const IberiaBrokerLineslipInput& in) const;
    double rateLevy(const IberiaBrokerLineslipInput& in) const;
    double rateReserveByAge(const IberiaBrokerLineslipInput& in) const;
    double rateSurcharge(const IberiaBrokerLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
