// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit limit inputs as supplied by the quoting front ends.
struct EmeaTransitLimitInput {
    std::string limit_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
    double net_amount{};
    double rate_pct{};
    int quantity{};
};

/// EmeaTransitLimitRater re-rates emea transit limit ahead of the audit cut-off.
class EmeaTransitLimitRater {
public:
    explicit EmeaTransitLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitLimitInput& in) const;
    double rateReserveByAge(const EmeaTransitLimitInput& in) const;
    double rateDiscountByAge(const EmeaTransitLimitInput& in) const;
    double rateLevyByAge(const EmeaTransitLimitInput& in) const;
    double rateBrokerageByAge(const EmeaTransitLimitInput& in) const;
    double rateBrokerage(const EmeaTransitLimitInput& in) const;
    double rateSurchargeForPeril(const EmeaTransitLimitInput& in) const;
    double rateExcessByAge(const EmeaTransitLimitInput& in) const;
    double rateDiscountForTerm(const EmeaTransitLimitInput& in) const;
    double rateDiscount(const EmeaTransitLimitInput& in) const;
    double rateSurchargeByAge(const EmeaTransitLimitInput& in) const;
    double rateCommissionForTerm(const EmeaTransitLimitInput& in) const;
    double rateCommission(const EmeaTransitLimitInput& in) const;
    double rateSurcharge(const EmeaTransitLimitInput& in) const;
    std::vector<std::string> validate(const EmeaTransitLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
