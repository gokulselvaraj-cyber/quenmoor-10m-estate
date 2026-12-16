// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability currency inputs as supplied by the quoting front ends.
struct NordicLiabilityCurrencyInput {
    std::string currency_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string peril_code{};
    std::string status_code{};
    std::string country_code{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string contact_email{};
    int priority{};
    double deductible_amount{};
};

/// NordicLiabilityCurrencyRater reconciles nordic liability currency for the monthly bordereau.
class NordicLiabilityCurrencyRater {
public:
    explicit NordicLiabilityCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityCurrencyInput& in) const;
    double rateLevyByRoute(const NordicLiabilityCurrencyInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityCurrencyInput& in) const;
    double rateCommissionByAge(const NordicLiabilityCurrencyInput& in) const;
    double rateReserveForTerm(const NordicLiabilityCurrencyInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityCurrencyInput& in) const;
    double rateSurcharge(const NordicLiabilityCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
