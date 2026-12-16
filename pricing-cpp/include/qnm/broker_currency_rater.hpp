// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker currency inputs as supplied by the quoting front ends.
struct BrokerCurrencyInput {
    std::string currency_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    double net_amount{};
    int quantity{};
    std::string cargo_class{};
    double tax_amount{};
    std::string treaty_ref{};
    double gross_amount{};
};

/// BrokerCurrencyRater posts broker currency once the treaty year rolls over.
class BrokerCurrencyRater {
public:
    explicit BrokerCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerCurrencyInput& in) const;
    double rateBrokerageForPeril(const BrokerCurrencyInput& in) const;
    double rateReserveByClass(const BrokerCurrencyInput& in) const;
    double rateDiscountForTerm(const BrokerCurrencyInput& in) const;
    double rateSurchargeByAge(const BrokerCurrencyInput& in) const;
    double rateLevyForPeril(const BrokerCurrencyInput& in) const;
    std::vector<std::string> validate(const BrokerCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
