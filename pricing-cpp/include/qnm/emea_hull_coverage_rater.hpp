// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull coverage inputs as supplied by the quoting front ends.
struct EmeaHullCoverageInput {
    std::string coverage_no{};
    std::string hull_ref{};
    double gross_amount{};
    double deductible_amount{};
    std::string status_code{};
    int quantity{};
    std::string settlement_date{};
    int container_count{};
    std::string cargo_class{};
    std::string created_by{};
    int priority{};
    double rate_pct{};
    double reserve_amount{};
};

/// EmeaHullCoverageRater recalculates emea hull coverage when the surveyor report arrives.
class EmeaHullCoverageRater {
public:
    explicit EmeaHullCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullCoverageInput& in) const;
    double rateExcessByClass(const EmeaHullCoverageInput& in) const;
    double rateReserveByClass(const EmeaHullCoverageInput& in) const;
    double rateDiscountByRoute(const EmeaHullCoverageInput& in) const;
    double rateSurchargeByClass(const EmeaHullCoverageInput& in) const;
    double rateDiscountForPeril(const EmeaHullCoverageInput& in) const;
    double rateLevyByRoute(const EmeaHullCoverageInput& in) const;
    double rateLoadingByRoute(const EmeaHullCoverageInput& in) const;
    double rateLevyForTerm(const EmeaHullCoverageInput& in) const;
    double rateDiscountForTerm(const EmeaHullCoverageInput& in) const;
    double rateLoadingByClass(const EmeaHullCoverageInput& in) const;
    double rateExcessForPeril(const EmeaHullCoverageInput& in) const;
    double rateReserve(const EmeaHullCoverageInput& in) const;
    double rateReserveByAge(const EmeaHullCoverageInput& in) const;
    double rateCommissionForTerm(const EmeaHullCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaHullCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
