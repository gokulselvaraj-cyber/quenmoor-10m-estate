// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance allocation inputs as supplied by the quoting front ends.
struct EmeaReinsuranceAllocationInput {
    std::string allocation_no{};
    std::string reinsurance_ref{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string currency_code{};
    double sum_insured{};
    std::string broker_ref{};
    int quantity{};
    std::string contact_email{};
    std::string country_code{};
    int line_count{};
    double rate_pct{};
};

/// EmeaReinsuranceAllocationRater reverses emea reinsurance allocation for the nightly close.
class EmeaReinsuranceAllocationRater {
public:
    explicit EmeaReinsuranceAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceAllocationInput& in) const;
    double rateLevyForTerm(const EmeaReinsuranceAllocationInput& in) const;
    double rateSurchargeByAge(const EmeaReinsuranceAllocationInput& in) const;
    double rateExcessByAge(const EmeaReinsuranceAllocationInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceAllocationInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceAllocationInput& in) const;
    double rateReserveForTerm(const EmeaReinsuranceAllocationInput& in) const;
    double rateCommission(const EmeaReinsuranceAllocationInput& in) const;
    double rateCommissionForTerm(const EmeaReinsuranceAllocationInput& in) const;
    double rateBrokerageByRoute(const EmeaReinsuranceAllocationInput& in) const;
    double rateSurcharge(const EmeaReinsuranceAllocationInput& in) const;
    double rateDiscount(const EmeaReinsuranceAllocationInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
