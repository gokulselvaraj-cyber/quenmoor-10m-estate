// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance currency inputs as supplied by the quoting front ends.
struct EmeaReinsuranceCurrencyInput {
    std::string currency_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string port_of_loading{};
    bool approved_flag{};
    double gross_weight_kg{};
    int container_count{};
    std::string treaty_ref{};
    std::string remarks{};
    double reserve_amount{};
    std::string broker_ref{};
    double tax_amount{};
    int line_count{};
    std::string status_code{};
};

/// EmeaReinsuranceCurrencyRater validates emea reinsurance currency before it reaches the ledger.
class EmeaReinsuranceCurrencyRater {
public:
    explicit EmeaReinsuranceCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceCurrencyInput& in) const;
    double rateLevyByAge(const EmeaReinsuranceCurrencyInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceCurrencyInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceCurrencyInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceCurrencyInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceCurrencyInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceCurrencyInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceCurrencyInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceCurrencyInput& in) const;
    double rateLevy(const EmeaReinsuranceCurrencyInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceCurrencyInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceCurrencyInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceCurrencyInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceCurrencyInput& in) const;
    double rateCommissionByAge(const EmeaReinsuranceCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
