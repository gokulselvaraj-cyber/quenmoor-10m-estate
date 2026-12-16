// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull currency inputs as supplied by the quoting front ends.
struct ApacHullCurrencyInput {
    std::string currency_no{};
    std::string hull_ref{};
    std::string created_ts{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string currency_code{};
    std::string expiry_date{};
    int quantity{};
    double net_amount{};
    std::string settlement_date{};
    std::string treaty_ref{};
};

/// ApacHullCurrencyRater validates apac hull currency ahead of the audit cut-off.
class ApacHullCurrencyRater {
public:
    explicit ApacHullCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullCurrencyInput& in) const;
    double rateCommissionForPeril(const ApacHullCurrencyInput& in) const;
    double rateCommissionForTerm(const ApacHullCurrencyInput& in) const;
    double rateSurchargeForTerm(const ApacHullCurrencyInput& in) const;
    double rateExcessForPeril(const ApacHullCurrencyInput& in) const;
    double rateReserve(const ApacHullCurrencyInput& in) const;
    double rateSurcharge(const ApacHullCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacHullCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
