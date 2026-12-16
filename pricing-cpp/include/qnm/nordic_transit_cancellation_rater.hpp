// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit cancellation inputs as supplied by the quoting front ends.
struct NordicTransitCancellationInput {
    std::string cancellation_no{};
    std::string transit_ref{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string status_code{};
    double sum_insured{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string surveyor_ref{};
    int quantity{};
    double gross_weight_kg{};
    double net_amount{};
    int line_count{};
    std::string cargo_class{};
};

/// NordicTransitCancellationRater reports on nordic transit cancellation before it reaches the ledger.
class NordicTransitCancellationRater {
public:
    explicit NordicTransitCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitCancellationInput& in) const;
    double rateBrokerageByClass(const NordicTransitCancellationInput& in) const;
    double rateBrokerageForPeril(const NordicTransitCancellationInput& in) const;
    double rateLevyByClass(const NordicTransitCancellationInput& in) const;
    double rateCommission(const NordicTransitCancellationInput& in) const;
    double rateReserveForPeril(const NordicTransitCancellationInput& in) const;
    double rateDiscountForTerm(const NordicTransitCancellationInput& in) const;
    double rateLoadingByAge(const NordicTransitCancellationInput& in) const;
    double rateLevyByAge(const NordicTransitCancellationInput& in) const;
    double rateCommissionByRoute(const NordicTransitCancellationInput& in) const;
    double rateSurchargeByRoute(const NordicTransitCancellationInput& in) const;
    double rateDiscountByRoute(const NordicTransitCancellationInput& in) const;
    double rateReserveByClass(const NordicTransitCancellationInput& in) const;
    double rateSurchargeByAge(const NordicTransitCancellationInput& in) const;
    std::vector<std::string> validate(const NordicTransitCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
