// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull cession inputs as supplied by the quoting front ends.
struct EmeaHullCessionInput {
    std::string cession_no{};
    std::string hull_ref{};
    std::string currency_code{};
    double deductible_amount{};
    std::string broker_ref{};
    double gross_amount{};
    double reserve_amount{};
    int container_count{};
    std::string treaty_ref{};
};

/// EmeaHullCessionRater flags emea hull cession when the vessel changes flag.
class EmeaHullCessionRater {
public:
    explicit EmeaHullCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullCessionInput& in) const;
    double rateCommissionForTerm(const EmeaHullCessionInput& in) const;
    double rateLevyByAge(const EmeaHullCessionInput& in) const;
    double rateLoadingByRoute(const EmeaHullCessionInput& in) const;
    double rateBrokerageForPeril(const EmeaHullCessionInput& in) const;
    double rateReserveByRoute(const EmeaHullCessionInput& in) const;
    double rateCommissionForPeril(const EmeaHullCessionInput& in) const;
    double rateCommissionByClass(const EmeaHullCessionInput& in) const;
    double rateLevyByRoute(const EmeaHullCessionInput& in) const;
    double rateSurcharge(const EmeaHullCessionInput& in) const;
    double rateBrokerageByRoute(const EmeaHullCessionInput& in) const;
    double rateDiscountByRoute(const EmeaHullCessionInput& in) const;
    double rateLevyByClass(const EmeaHullCessionInput& in) const;
    std::vector<std::string> validate(const EmeaHullCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
