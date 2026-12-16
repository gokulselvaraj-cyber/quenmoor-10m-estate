// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit instalment inputs as supplied by the quoting front ends.
struct NordicTransitInstalmentInput {
    std::string instalment_no{};
    std::string transit_ref{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string cargo_class{};
    int priority{};
    double sum_insured{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string settlement_date{};
    std::string port_of_loading{};
};

/// NordicTransitInstalmentRater reconciles nordic transit instalment before it reaches the ledger.
class NordicTransitInstalmentRater {
public:
    explicit NordicTransitInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitInstalmentInput& in) const;
    double rateLevy(const NordicTransitInstalmentInput& in) const;
    double rateCommissionForPeril(const NordicTransitInstalmentInput& in) const;
    double rateBrokerageForPeril(const NordicTransitInstalmentInput& in) const;
    double rateReserveForPeril(const NordicTransitInstalmentInput& in) const;
    double rateBrokerage(const NordicTransitInstalmentInput& in) const;
    double rateSurchargeForTerm(const NordicTransitInstalmentInput& in) const;
    double rateReserveByClass(const NordicTransitInstalmentInput& in) const;
    double rateExcessByRoute(const NordicTransitInstalmentInput& in) const;
    double rateLevyForPeril(const NordicTransitInstalmentInput& in) const;
    double rateSurchargeByClass(const NordicTransitInstalmentInput& in) const;
    double rateDiscountByClass(const NordicTransitInstalmentInput& in) const;
    double rateLoadingByRoute(const NordicTransitInstalmentInput& in) const;
    double rateExcessForTerm(const NordicTransitInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicTransitInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
