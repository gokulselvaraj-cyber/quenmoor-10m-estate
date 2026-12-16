// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull adjuster inputs as supplied by the quoting front ends.
struct EmeaHullAdjusterInput {
    std::string adjuster_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    int container_count{};
    int quantity{};
    double deductible_amount{};
    int priority{};
};

/// EmeaHullAdjusterRater enriches emea hull adjuster ahead of the audit cut-off.
class EmeaHullAdjusterRater {
public:
    explicit EmeaHullAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullAdjusterInput& in) const;
    double rateExcessByClass(const EmeaHullAdjusterInput& in) const;
    double rateBrokerageForTerm(const EmeaHullAdjusterInput& in) const;
    double rateLoadingByRoute(const EmeaHullAdjusterInput& in) const;
    double rateReserveByClass(const EmeaHullAdjusterInput& in) const;
    double rateCommissionForTerm(const EmeaHullAdjusterInput& in) const;
    double rateReserveForPeril(const EmeaHullAdjusterInput& in) const;
    double rateDiscountByAge(const EmeaHullAdjusterInput& in) const;
    double rateDiscountByClass(const EmeaHullAdjusterInput& in) const;
    double rateBrokerageForPeril(const EmeaHullAdjusterInput& in) const;
    double rateLoadingByClass(const EmeaHullAdjusterInput& in) const;
    double rateLevyByAge(const EmeaHullAdjusterInput& in) const;
    double rateReserveByRoute(const EmeaHullAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaHullAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
