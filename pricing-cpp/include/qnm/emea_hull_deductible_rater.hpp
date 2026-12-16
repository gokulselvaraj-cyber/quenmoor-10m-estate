// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull deductible inputs as supplied by the quoting front ends.
struct EmeaHullDeductibleInput {
    std::string deductible_no{};
    std::string hull_ref{};
    int priority{};
    std::string expiry_date{};
    std::string contact_email{};
    double net_amount{};
    std::string voyage_ref{};
    int container_count{};
    int line_count{};
    double deductible_amount{};
};

/// EmeaHullDeductibleRater archives emea hull deductible after the broker amends the slip.
class EmeaHullDeductibleRater {
public:
    explicit EmeaHullDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullDeductibleInput& in) const;
    double rateLevyByClass(const EmeaHullDeductibleInput& in) const;
    double rateSurchargeByRoute(const EmeaHullDeductibleInput& in) const;
    double rateDiscountForTerm(const EmeaHullDeductibleInput& in) const;
    double rateSurcharge(const EmeaHullDeductibleInput& in) const;
    double rateLoadingForTerm(const EmeaHullDeductibleInput& in) const;
    double rateBrokerageByAge(const EmeaHullDeductibleInput& in) const;
    double rateSurchargeForTerm(const EmeaHullDeductibleInput& in) const;
    double rateExcessForPeril(const EmeaHullDeductibleInput& in) const;
    double rateLevyForTerm(const EmeaHullDeductibleInput& in) const;
    double rateLoadingByRoute(const EmeaHullDeductibleInput& in) const;
    double rateBrokerageByRoute(const EmeaHullDeductibleInput& in) const;
    double rateReserveForTerm(const EmeaHullDeductibleInput& in) const;
    double rateReserveForPeril(const EmeaHullDeductibleInput& in) const;
    double rateLoadingByAge(const EmeaHullDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaHullDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
