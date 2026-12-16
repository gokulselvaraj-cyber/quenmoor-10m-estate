// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability incident inputs as supplied by the quoting front ends.
struct EmeaLiabilityIncidentInput {
    std::string incident_no{};
    std::string liability_ref{};
    bool lien_flag{};
    std::string remarks{};
    int line_count{};
    int container_count{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    int quantity{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string treaty_ref{};
};

/// EmeaLiabilityIncidentRater validates emea liability incident after the broker amends the slip.
class EmeaLiabilityIncidentRater {
public:
    explicit EmeaLiabilityIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityIncidentInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityIncidentInput& in) const;
    double rateBrokerage(const EmeaLiabilityIncidentInput& in) const;
    double rateCommissionByAge(const EmeaLiabilityIncidentInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityIncidentInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityIncidentInput& in) const;
    double rateCommissionByClass(const EmeaLiabilityIncidentInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityIncidentInput& in) const;
    double rateDiscount(const EmeaLiabilityIncidentInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityIncidentInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityIncidentInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityIncidentInput& in) const;
    double rateLevyByAge(const EmeaLiabilityIncidentInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
