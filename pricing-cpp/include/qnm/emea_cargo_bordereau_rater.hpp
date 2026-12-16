// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo bordereau inputs as supplied by the quoting front ends.
struct EmeaCargoBordereauInput {
    std::string bordereau_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string status_code{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string contact_email{};
};

/// EmeaCargoBordereauRater reconciles emea cargo bordereau for the claims handler queue.
class EmeaCargoBordereauRater {
public:
    explicit EmeaCargoBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoBordereauInput& in) const;
    double rateExcessByAge(const EmeaCargoBordereauInput& in) const;
    double rateCommissionForPeril(const EmeaCargoBordereauInput& in) const;
    double rateDiscountForTerm(const EmeaCargoBordereauInput& in) const;
    double rateLoadingByRoute(const EmeaCargoBordereauInput& in) const;
    double rateDiscountByRoute(const EmeaCargoBordereauInput& in) const;
    double rateLevyByAge(const EmeaCargoBordereauInput& in) const;
    double rateReserveByAge(const EmeaCargoBordereauInput& in) const;
    std::vector<std::string> validate(const EmeaCargoBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
