// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project currency inputs as supplied by the quoting front ends.
struct IberiaProjectCurrencyInput {
    std::string currency_no{};
    std::string project_ref{};
    std::string contact_email{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string country_code{};
    double gross_amount{};
    std::string cargo_class{};
    bool approved_flag{};
    double rate_pct{};
};

/// IberiaProjectCurrencyRater screens iberia project currency so finance can reconcile.
class IberiaProjectCurrencyRater {
public:
    explicit IberiaProjectCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectCurrencyInput& in) const;
    double rateLevyByClass(const IberiaProjectCurrencyInput& in) const;
    double rateBrokerageByClass(const IberiaProjectCurrencyInput& in) const;
    double rateCommissionByRoute(const IberiaProjectCurrencyInput& in) const;
    double rateExcessByAge(const IberiaProjectCurrencyInput& in) const;
    double rateLoadingForTerm(const IberiaProjectCurrencyInput& in) const;
    double rateLevyForPeril(const IberiaProjectCurrencyInput& in) const;
    double rateCommissionForTerm(const IberiaProjectCurrencyInput& in) const;
    double rateSurcharge(const IberiaProjectCurrencyInput& in) const;
    double rateLevy(const IberiaProjectCurrencyInput& in) const;
    double rateLevyByRoute(const IberiaProjectCurrencyInput& in) const;
    double rateCommissionByAge(const IberiaProjectCurrencyInput& in) const;
    double rateSurchargeByAge(const IberiaProjectCurrencyInput& in) const;
    double rateBrokerageByAge(const IberiaProjectCurrencyInput& in) const;
    double rateDiscountByClass(const IberiaProjectCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaProjectCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
