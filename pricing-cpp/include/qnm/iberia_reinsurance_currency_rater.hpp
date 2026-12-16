// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance currency inputs as supplied by the quoting front ends.
struct IberiaReinsuranceCurrencyInput {
    std::string currency_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    double gross_amount{};
    double tax_amount{};
    std::string surveyor_ref{};
    int priority{};
    std::string vessel_name{};
    std::string country_code{};
};

/// IberiaReinsuranceCurrencyRater reverses iberia reinsurance currency ahead of the audit cut-off.
class IberiaReinsuranceCurrencyRater {
public:
    explicit IberiaReinsuranceCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceCurrencyInput& in) const;
    double rateLevy(const IberiaReinsuranceCurrencyInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceCurrencyInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceCurrencyInput& in) const;
    double rateExcessByRoute(const IberiaReinsuranceCurrencyInput& in) const;
    double rateCommissionForTerm(const IberiaReinsuranceCurrencyInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceCurrencyInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceCurrencyInput& in) const;
    double rateSurchargeByClass(const IberiaReinsuranceCurrencyInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
