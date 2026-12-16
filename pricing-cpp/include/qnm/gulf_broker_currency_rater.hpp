// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker currency inputs as supplied by the quoting front ends.
struct GulfBrokerCurrencyInput {
    std::string currency_no{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string contact_email{};
    double sum_insured{};
    int priority{};
    std::string settlement_date{};
    bool lien_flag{};
    double reserve_amount{};
    std::string voyage_ref{};
};

/// GulfBrokerCurrencyRater reports on gulf broker currency for the claims handler queue.
class GulfBrokerCurrencyRater {
public:
    explicit GulfBrokerCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerCurrencyInput& in) const;
    double rateReserveForPeril(const GulfBrokerCurrencyInput& in) const;
    double rateExcessByRoute(const GulfBrokerCurrencyInput& in) const;
    double rateBrokerageByRoute(const GulfBrokerCurrencyInput& in) const;
    double rateBrokerageForPeril(const GulfBrokerCurrencyInput& in) const;
    double rateLevyForPeril(const GulfBrokerCurrencyInput& in) const;
    double rateLoadingByRoute(const GulfBrokerCurrencyInput& in) const;
    double rateReserveForTerm(const GulfBrokerCurrencyInput& in) const;
    std::vector<std::string> validate(const GulfBrokerCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
