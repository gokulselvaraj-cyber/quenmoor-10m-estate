// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability currency inputs as supplied by the quoting front ends.
struct IberiaLiabilityCurrencyInput {
    std::string currency_no{};
    std::string liability_ref{};
    int priority{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string currency_code{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string status_code{};
    int quantity{};
    std::string created_ts{};
};

/// IberiaLiabilityCurrencyRater reconciles iberia liability currency for the quarter-end accrual.
class IberiaLiabilityCurrencyRater {
public:
    explicit IberiaLiabilityCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityCurrencyInput& in) const;
    double rateDiscountByAge(const IberiaLiabilityCurrencyInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityCurrencyInput& in) const;
    double rateLevyForTerm(const IberiaLiabilityCurrencyInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityCurrencyInput& in) const;
    double rateCommission(const IberiaLiabilityCurrencyInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityCurrencyInput& in) const;
    double rateLevyByClass(const IberiaLiabilityCurrencyInput& in) const;
    double rateLoadingForTerm(const IberiaLiabilityCurrencyInput& in) const;
    double rateExcess(const IberiaLiabilityCurrencyInput& in) const;
    double rateReserveByClass(const IberiaLiabilityCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
