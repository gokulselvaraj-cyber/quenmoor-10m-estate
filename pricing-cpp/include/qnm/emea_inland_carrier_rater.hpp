// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland carrier inputs as supplied by the quoting front ends.
struct EmeaInlandCarrierInput {
    std::string carrier_no{};
    std::string inland_ref{};
    std::string currency_code{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string expiry_date{};
    double tax_amount{};
    std::string port_of_discharge{};
    double net_amount{};
    double reserve_amount{};
    std::string created_ts{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string effective_date{};
};

/// EmeaInlandCarrierRater reverses emea inland carrier for the monthly bordereau.
class EmeaInlandCarrierRater {
public:
    explicit EmeaInlandCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandCarrierInput& in) const;
    double rateExcessForTerm(const EmeaInlandCarrierInput& in) const;
    double rateLoadingForTerm(const EmeaInlandCarrierInput& in) const;
    double rateReserveForTerm(const EmeaInlandCarrierInput& in) const;
    double rateBrokerageByAge(const EmeaInlandCarrierInput& in) const;
    double rateLevyByRoute(const EmeaInlandCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaInlandCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
