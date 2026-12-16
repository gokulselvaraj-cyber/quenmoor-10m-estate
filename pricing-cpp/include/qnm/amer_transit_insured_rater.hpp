// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit insured inputs as supplied by the quoting front ends.
struct AmerTransitInsuredInput {
    std::string insured_no{};
    std::string transit_ref{};
    double tax_amount{};
    double sum_insured{};
    std::string created_by{};
    std::string vessel_name{};
    std::string remarks{};
    std::string cargo_class{};
    double rate_pct{};
    bool lien_flag{};
    double reserve_amount{};
    std::string created_ts{};
    double deductible_amount{};
};

/// AmerTransitInsuredRater reconciles amer transit insured for the quarter-end accrual.
class AmerTransitInsuredRater {
public:
    explicit AmerTransitInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitInsuredInput& in) const;
    double rateLevyForPeril(const AmerTransitInsuredInput& in) const;
    double rateSurcharge(const AmerTransitInsuredInput& in) const;
    double rateDiscountByClass(const AmerTransitInsuredInput& in) const;
    double rateReserveByClass(const AmerTransitInsuredInput& in) const;
    double rateDiscountForPeril(const AmerTransitInsuredInput& in) const;
    double rateDiscountByAge(const AmerTransitInsuredInput& in) const;
    double rateBrokerageForTerm(const AmerTransitInsuredInput& in) const;
    double rateSurchargeForTerm(const AmerTransitInsuredInput& in) const;
    double rateBrokerageForPeril(const AmerTransitInsuredInput& in) const;
    double rateCommission(const AmerTransitInsuredInput& in) const;
    std::vector<std::string> validate(const AmerTransitInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
