// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo currency inputs as supplied by the quoting front ends.
struct CargoCurrencyInput {
    std::string currency_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string peril_code{};
    bool lien_flag{};
    int container_count{};
    std::string contact_email{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string port_of_discharge{};
};

/// CargoCurrencyRater screens cargo currency so finance can reconcile.
class CargoCurrencyRater {
public:
    explicit CargoCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoCurrencyInput& in) const;
    double rateDiscountForPeril(const CargoCurrencyInput& in) const;
    double rateSurchargeForTerm(const CargoCurrencyInput& in) const;
    double rateCommissionByAge(const CargoCurrencyInput& in) const;
    double rateLoadingForPeril(const CargoCurrencyInput& in) const;
    double rateBrokerageForTerm(const CargoCurrencyInput& in) const;
    double rateExcessByClass(const CargoCurrencyInput& in) const;
    double rateSurchargeByRoute(const CargoCurrencyInput& in) const;
    double rateBrokerageByAge(const CargoCurrencyInput& in) const;
    double rateDiscountByClass(const CargoCurrencyInput& in) const;
    double rateReserveForPeril(const CargoCurrencyInput& in) const;
    double rateReserveByClass(const CargoCurrencyInput& in) const;
    double rateCommissionByRoute(const CargoCurrencyInput& in) const;
    double rateLoadingByAge(const CargoCurrencyInput& in) const;
    double rateBrokerageForPeril(const CargoCurrencyInput& in) const;
    std::vector<std::string> validate(const CargoCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
