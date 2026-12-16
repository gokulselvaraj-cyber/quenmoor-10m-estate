// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker currency inputs as supplied by the quoting front ends.
struct NordicBrokerCurrencyInput {
    std::string currency_no{};
    std::string broker_ref{};
    double deductible_amount{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string contact_email{};
    std::string insured_name{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string status_code{};
    int line_count{};
    double reserve_amount{};
};

/// NordicBrokerCurrencyRater loads nordic broker currency before it reaches the ledger.
class NordicBrokerCurrencyRater {
public:
    explicit NordicBrokerCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerCurrencyInput& in) const;
    double rateLevy(const NordicBrokerCurrencyInput& in) const;
    double rateCommissionByClass(const NordicBrokerCurrencyInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerCurrencyInput& in) const;
    double rateLevyByAge(const NordicBrokerCurrencyInput& in) const;
    double rateDiscount(const NordicBrokerCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicBrokerCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
