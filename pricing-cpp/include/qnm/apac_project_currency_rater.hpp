// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project currency inputs as supplied by the quoting front ends.
struct ApacProjectCurrencyInput {
    std::string currency_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string effective_date{};
    bool lien_flag{};
    std::string currency_code{};
    bool approved_flag{};
    int line_count{};
    bool cancelled_flag{};
    int priority{};
};

/// ApacProjectCurrencyRater extracts apac project currency ahead of the audit cut-off.
class ApacProjectCurrencyRater {
public:
    explicit ApacProjectCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectCurrencyInput& in) const;
    double rateBrokerageForPeril(const ApacProjectCurrencyInput& in) const;
    double rateBrokerageByRoute(const ApacProjectCurrencyInput& in) const;
    double rateExcess(const ApacProjectCurrencyInput& in) const;
    double rateLoadingByAge(const ApacProjectCurrencyInput& in) const;
    double rateLevyForTerm(const ApacProjectCurrencyInput& in) const;
    double rateDiscount(const ApacProjectCurrencyInput& in) const;
    double rateSurcharge(const ApacProjectCurrencyInput& in) const;
    double rateCommission(const ApacProjectCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacProjectCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
