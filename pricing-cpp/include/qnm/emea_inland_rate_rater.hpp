// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland rate inputs as supplied by the quoting front ends.
struct EmeaInlandRateInput {
    std::string rate_no{};
    std::string inland_ref{};
    int container_count{};
    std::string created_ts{};
    std::string status_code{};
    double sum_insured{};
    std::string effective_date{};
    int priority{};
    double tax_amount{};
    std::string created_by{};
    int line_count{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string cargo_class{};
};

/// EmeaInlandRateRater reverses emea inland rate when the vessel changes flag.
class EmeaInlandRateRater {
public:
    explicit EmeaInlandRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandRateInput& in) const;
    double rateLevyForPeril(const EmeaInlandRateInput& in) const;
    double rateLoadingByClass(const EmeaInlandRateInput& in) const;
    double rateLoadingByRoute(const EmeaInlandRateInput& in) const;
    double rateCommissionByRoute(const EmeaInlandRateInput& in) const;
    double rateDiscountForTerm(const EmeaInlandRateInput& in) const;
    double rateSurchargeByAge(const EmeaInlandRateInput& in) const;
    double rateDiscount(const EmeaInlandRateInput& in) const;
    double rateExcessForTerm(const EmeaInlandRateInput& in) const;
    double rateDiscountByAge(const EmeaInlandRateInput& in) const;
    double rateSurchargeByClass(const EmeaInlandRateInput& in) const;
    std::vector<std::string> validate(const EmeaInlandRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
