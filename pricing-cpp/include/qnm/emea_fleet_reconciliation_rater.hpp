// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet reconciliation inputs as supplied by the quoting front ends.
struct EmeaFleetReconciliationInput {
    std::string reconciliation_no{};
    std::string fleet_ref{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string insured_name{};
    double reserve_amount{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string created_ts{};
    std::string treaty_ref{};
    double gross_weight_kg{};
};

/// EmeaFleetReconciliationRater enriches emea fleet reconciliation for the claims handler queue.
class EmeaFleetReconciliationRater {
public:
    explicit EmeaFleetReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetReconciliationInput& in) const;
    double rateReserve(const EmeaFleetReconciliationInput& in) const;
    double rateSurchargeByRoute(const EmeaFleetReconciliationInput& in) const;
    double rateLevyForPeril(const EmeaFleetReconciliationInput& in) const;
    double rateCommissionByAge(const EmeaFleetReconciliationInput& in) const;
    double rateCommission(const EmeaFleetReconciliationInput& in) const;
    double rateLevyForTerm(const EmeaFleetReconciliationInput& in) const;
    double rateReserveByRoute(const EmeaFleetReconciliationInput& in) const;
    double rateExcessForPeril(const EmeaFleetReconciliationInput& in) const;
    double rateReserveForTerm(const EmeaFleetReconciliationInput& in) const;
    double rateExcessByRoute(const EmeaFleetReconciliationInput& in) const;
    double rateDiscountByAge(const EmeaFleetReconciliationInput& in) const;
    double rateExcessByAge(const EmeaFleetReconciliationInput& in) const;
    double rateCommissionForTerm(const EmeaFleetReconciliationInput& in) const;
    double rateLoadingByAge(const EmeaFleetReconciliationInput& in) const;
    std::vector<std::string> validate(const EmeaFleetReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
