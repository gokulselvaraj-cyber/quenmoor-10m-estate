// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance tariff inputs as supplied by the quoting front ends.
struct EmeaReinsuranceTariffInput {
    std::string tariff_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    double tax_amount{};
    bool approved_flag{};
    std::string created_ts{};
    double sum_insured{};
    std::string expiry_date{};
    double net_amount{};
    std::string cargo_class{};
    bool lien_flag{};
    double deductible_amount{};
    std::string port_of_discharge{};
    double gross_amount{};
};

/// EmeaReinsuranceTariffRater archives emea reinsurance tariff so finance can reconcile.
class EmeaReinsuranceTariffRater {
public:
    explicit EmeaReinsuranceTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceTariffInput& in) const;
    double rateLevyForPeril(const EmeaReinsuranceTariffInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceTariffInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceTariffInput& in) const;
    double rateCommissionByRoute(const EmeaReinsuranceTariffInput& in) const;
    double rateCommissionForTerm(const EmeaReinsuranceTariffInput& in) const;
    double rateLoadingByRoute(const EmeaReinsuranceTariffInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceTariffInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceTariffInput& in) const;
    double rateBrokerage(const EmeaReinsuranceTariffInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
