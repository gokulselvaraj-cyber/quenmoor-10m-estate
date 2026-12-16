// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine bordereau inputs as supplied by the quoting front ends.
struct IberiaMarineBordereauInput {
    std::string bordereau_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    double rate_pct{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string created_by{};
    std::string port_of_discharge{};
};

/// IberiaMarineBordereauRater archives iberia marine bordereau for the quarter-end accrual.
class IberiaMarineBordereauRater {
public:
    explicit IberiaMarineBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineBordereauInput& in) const;
    double rateLevyForPeril(const IberiaMarineBordereauInput& in) const;
    double rateExcessForTerm(const IberiaMarineBordereauInput& in) const;
    double rateExcessForPeril(const IberiaMarineBordereauInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineBordereauInput& in) const;
    double rateDiscountForTerm(const IberiaMarineBordereauInput& in) const;
    double rateReserve(const IberiaMarineBordereauInput& in) const;
    double rateLoadingByAge(const IberiaMarineBordereauInput& in) const;
    double rateExcessByClass(const IberiaMarineBordereauInput& in) const;
    double rateSurchargeByClass(const IberiaMarineBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaMarineBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
