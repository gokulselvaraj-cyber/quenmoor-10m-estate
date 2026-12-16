// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker currency inputs as supplied by the quoting front ends.
struct IberiaBrokerCurrencyInput {
    std::string currency_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string expiry_date{};
    int quantity{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string cargo_class{};
};

/// IberiaBrokerCurrencyRater reconciles iberia broker currency once the treaty year rolls over.
class IberiaBrokerCurrencyRater {
public:
    explicit IberiaBrokerCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerCurrencyInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerCurrencyInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerCurrencyInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerCurrencyInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerCurrencyInput& in) const;
    double rateCommissionByAge(const IberiaBrokerCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
