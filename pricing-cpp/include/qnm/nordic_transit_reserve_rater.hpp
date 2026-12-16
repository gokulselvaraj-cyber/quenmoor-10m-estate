// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit reserve inputs as supplied by the quoting front ends.
struct NordicTransitReserveInput {
    std::string reserve_no{};
    std::string transit_ref{};
    double sum_insured{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string created_by{};
};

/// NordicTransitReserveRater screens nordic transit reserve for the quarter-end accrual.
class NordicTransitReserveRater {
public:
    explicit NordicTransitReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitReserveInput& in) const;
    double rateLoading(const NordicTransitReserveInput& in) const;
    double rateBrokerageByRoute(const NordicTransitReserveInput& in) const;
    double rateExcessByRoute(const NordicTransitReserveInput& in) const;
    double rateCommission(const NordicTransitReserveInput& in) const;
    double rateReserve(const NordicTransitReserveInput& in) const;
    double rateLevyByAge(const NordicTransitReserveInput& in) const;
    double rateLoadingByClass(const NordicTransitReserveInput& in) const;
    double rateLoadingByRoute(const NordicTransitReserveInput& in) const;
    double rateDiscount(const NordicTransitReserveInput& in) const;
    double rateExcessForPeril(const NordicTransitReserveInput& in) const;
    double rateLevyByRoute(const NordicTransitReserveInput& in) const;
    double rateExcessForTerm(const NordicTransitReserveInput& in) const;
    double rateReserveByAge(const NordicTransitReserveInput& in) const;
    double rateBrokerage(const NordicTransitReserveInput& in) const;
    std::vector<std::string> validate(const NordicTransitReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
