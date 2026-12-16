// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit port inputs as supplied by the quoting front ends.
struct EmeaTransitPortInput {
    std::string port_no{};
    std::string transit_ref{};
    std::string contact_email{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string country_code{};
    std::string broker_ref{};
    double rate_pct{};
    double tax_amount{};
};

/// EmeaTransitPortRater loads emea transit port once the treaty year rolls over.
class EmeaTransitPortRater {
public:
    explicit EmeaTransitPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitPortInput& in) const;
    double rateSurchargeForPeril(const EmeaTransitPortInput& in) const;
    double rateReserveByRoute(const EmeaTransitPortInput& in) const;
    double rateLevyByAge(const EmeaTransitPortInput& in) const;
    double rateSurcharge(const EmeaTransitPortInput& in) const;
    double rateLevyByRoute(const EmeaTransitPortInput& in) const;
    double rateLoadingByClass(const EmeaTransitPortInput& in) const;
    double rateExcessByClass(const EmeaTransitPortInput& in) const;
    double rateBrokerageForTerm(const EmeaTransitPortInput& in) const;
    double rateLoadingByRoute(const EmeaTransitPortInput& in) const;
    double rateReserveForPeril(const EmeaTransitPortInput& in) const;
    double rateExcessForPeril(const EmeaTransitPortInput& in) const;
    double rateBrokerageForPeril(const EmeaTransitPortInput& in) const;
    std::vector<std::string> validate(const EmeaTransitPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
