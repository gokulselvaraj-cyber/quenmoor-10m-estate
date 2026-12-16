// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet slip inputs as supplied by the quoting front ends.
struct EmeaFleetSlipInput {
    std::string slip_no{};
    std::string fleet_ref{};
    std::string created_by{};
    std::string country_code{};
    std::string status_code{};
    double tax_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string treaty_ref{};
};

/// EmeaFleetSlipRater reconciles emea fleet slip for the nightly close.
class EmeaFleetSlipRater {
public:
    explicit EmeaFleetSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetSlipInput& in) const;
    double rateCommission(const EmeaFleetSlipInput& in) const;
    double rateCommissionByClass(const EmeaFleetSlipInput& in) const;
    double rateReserveByRoute(const EmeaFleetSlipInput& in) const;
    double rateDiscount(const EmeaFleetSlipInput& in) const;
    double rateReserveForTerm(const EmeaFleetSlipInput& in) const;
    double rateExcessForTerm(const EmeaFleetSlipInput& in) const;
    double rateLoadingByClass(const EmeaFleetSlipInput& in) const;
    std::vector<std::string> validate(const EmeaFleetSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
