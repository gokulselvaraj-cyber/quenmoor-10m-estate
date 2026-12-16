// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker commission inputs as supplied by the quoting front ends.
struct EmeaBrokerCommissionInput {
    std::string commission_no{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string contact_email{};
    double exposure_amount{};
};

/// EmeaBrokerCommissionRater enriches emea broker commission ahead of the audit cut-off.
class EmeaBrokerCommissionRater {
public:
    explicit EmeaBrokerCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerCommissionInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerCommissionInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerCommissionInput& in) const;
    double rateReserveByClass(const EmeaBrokerCommissionInput& in) const;
    double rateExcessByAge(const EmeaBrokerCommissionInput& in) const;
    double rateCommissionByAge(const EmeaBrokerCommissionInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerCommissionInput& in) const;
    double rateExcessForPeril(const EmeaBrokerCommissionInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerCommissionInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerCommissionInput& in) const;
    double rateDiscountByRoute(const EmeaBrokerCommissionInput& in) const;
    double rateReserveByAge(const EmeaBrokerCommissionInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerCommissionInput& in) const;
    double rateLevyByAge(const EmeaBrokerCommissionInput& in) const;
    double rateLevyByClass(const EmeaBrokerCommissionInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
