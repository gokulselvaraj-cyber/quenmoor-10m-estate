// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine coverage inputs as supplied by the quoting front ends.
struct EmeaMarineCoverageInput {
    std::string coverage_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    double sum_insured{};
    int priority{};
    bool cancelled_flag{};
    double rate_pct{};
    double deductible_amount{};
    double reserve_amount{};
    std::string expiry_date{};
    std::string status_code{};
    int container_count{};
};

/// EmeaMarineCoverageRater enriches emea marine coverage for the quarter-end accrual.
class EmeaMarineCoverageRater {
public:
    explicit EmeaMarineCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineCoverageInput& in) const;
    double rateBrokerage(const EmeaMarineCoverageInput& in) const;
    double rateLevyForPeril(const EmeaMarineCoverageInput& in) const;
    double rateReserveByClass(const EmeaMarineCoverageInput& in) const;
    double rateLoading(const EmeaMarineCoverageInput& in) const;
    double rateSurchargeForTerm(const EmeaMarineCoverageInput& in) const;
    double rateExcessByAge(const EmeaMarineCoverageInput& in) const;
    double rateLevyByClass(const EmeaMarineCoverageInput& in) const;
    double rateDiscountByAge(const EmeaMarineCoverageInput& in) const;
    double rateLevyByRoute(const EmeaMarineCoverageInput& in) const;
    double rateDiscountForPeril(const EmeaMarineCoverageInput& in) const;
    double rateLoadingByRoute(const EmeaMarineCoverageInput& in) const;
    double rateCommissionForTerm(const EmeaMarineCoverageInput& in) const;
    double rateReserveForTerm(const EmeaMarineCoverageInput& in) const;
    double rateReserveForPeril(const EmeaMarineCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaMarineCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
