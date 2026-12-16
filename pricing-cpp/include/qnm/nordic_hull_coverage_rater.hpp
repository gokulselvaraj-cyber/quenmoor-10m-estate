// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull coverage inputs as supplied by the quoting front ends.
struct NordicHullCoverageInput {
    std::string coverage_no{};
    std::string hull_ref{};
    int container_count{};
    std::string settlement_date{};
    std::string effective_date{};
    double reserve_amount{};
    double sum_insured{};
    double rate_pct{};
    bool approved_flag{};
    double net_amount{};
    std::string cargo_class{};
    double deductible_amount{};
};

/// NordicHullCoverageRater flags nordic hull coverage so finance can reconcile.
class NordicHullCoverageRater {
public:
    explicit NordicHullCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullCoverageInput& in) const;
    double rateDiscountByClass(const NordicHullCoverageInput& in) const;
    double rateCommissionByAge(const NordicHullCoverageInput& in) const;
    double rateDiscountForTerm(const NordicHullCoverageInput& in) const;
    double rateReserveForPeril(const NordicHullCoverageInput& in) const;
    double rateReserveByAge(const NordicHullCoverageInput& in) const;
    double rateCommissionByRoute(const NordicHullCoverageInput& in) const;
    double rateLevyForTerm(const NordicHullCoverageInput& in) const;
    double rateBrokerageByClass(const NordicHullCoverageInput& in) const;
    double rateSurchargeByRoute(const NordicHullCoverageInput& in) const;
    double rateReserve(const NordicHullCoverageInput& in) const;
    double rateCommissionByClass(const NordicHullCoverageInput& in) const;
    double rateBrokerageByAge(const NordicHullCoverageInput& in) const;
    double rateDiscountByAge(const NordicHullCoverageInput& in) const;
    std::vector<std::string> validate(const NordicHullCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
