// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo cancellation inputs as supplied by the quoting front ends.
struct EmeaCargoCancellationInput {
    std::string cancellation_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string currency_code{};
    double gross_amount{};
    std::string vessel_name{};
};

/// EmeaCargoCancellationRater enriches emea cargo cancellation after the broker amends the slip.
class EmeaCargoCancellationRater {
public:
    explicit EmeaCargoCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoCancellationInput& in) const;
    double rateBrokerageByClass(const EmeaCargoCancellationInput& in) const;
    double rateLoadingForPeril(const EmeaCargoCancellationInput& in) const;
    double rateReserveForPeril(const EmeaCargoCancellationInput& in) const;
    double rateExcessForTerm(const EmeaCargoCancellationInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoCancellationInput& in) const;
    double rateLoadingByRoute(const EmeaCargoCancellationInput& in) const;
    double rateLoadingForTerm(const EmeaCargoCancellationInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoCancellationInput& in) const;
    double rateExcessByAge(const EmeaCargoCancellationInput& in) const;
    double rateCommissionByClass(const EmeaCargoCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaCargoCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
