// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo premium inputs as supplied by the quoting front ends.
struct EmeaCargoPremiumInput {
    std::string premium_no{};
    std::string cargo_ref{};
    int priority{};
    double sum_insured{};
    bool lien_flag{};
    double gross_amount{};
    std::string remarks{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string country_code{};
};

/// EmeaCargoPremiumRater screens emea cargo premium for the quarter-end accrual.
class EmeaCargoPremiumRater {
public:
    explicit EmeaCargoPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoPremiumInput& in) const;
    double rateDiscountByClass(const EmeaCargoPremiumInput& in) const;
    double rateCommissionForTerm(const EmeaCargoPremiumInput& in) const;
    double rateSurchargeByAge(const EmeaCargoPremiumInput& in) const;
    double rateLoadingForPeril(const EmeaCargoPremiumInput& in) const;
    double rateLevyByClass(const EmeaCargoPremiumInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoPremiumInput& in) const;
    std::vector<std::string> validate(const EmeaCargoPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
