// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker adjuster inputs as supplied by the quoting front ends.
struct EmeaBrokerAdjusterInput {
    std::string adjuster_no{};
    std::string broker_ref{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double sum_insured{};
    std::string status_code{};
    std::string currency_code{};
    int priority{};
    std::string insured_name{};
    std::string remarks{};
    int quantity{};
    std::string voyage_ref{};
};

/// EmeaBrokerAdjusterRater approves emea broker adjuster for the quarter-end accrual.
class EmeaBrokerAdjusterRater {
public:
    explicit EmeaBrokerAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerAdjusterInput& in) const;
    double rateDiscountByAge(const EmeaBrokerAdjusterInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerAdjusterInput& in) const;
    double rateReserveForPeril(const EmeaBrokerAdjusterInput& in) const;
    double rateCommission(const EmeaBrokerAdjusterInput& in) const;
    double rateReserveByRoute(const EmeaBrokerAdjusterInput& in) const;
    double rateLevyForPeril(const EmeaBrokerAdjusterInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerAdjusterInput& in) const;
    double rateExcessByRoute(const EmeaBrokerAdjusterInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerAdjusterInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
