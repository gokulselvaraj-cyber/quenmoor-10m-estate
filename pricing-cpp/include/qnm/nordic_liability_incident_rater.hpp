// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability incident inputs as supplied by the quoting front ends.
struct NordicLiabilityIncidentInput {
    std::string incident_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double reserve_amount{};
    bool lien_flag{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string effective_date{};
    double gross_amount{};
    std::string vessel_name{};
};

/// NordicLiabilityIncidentRater re-rates nordic liability incident after the broker amends the slip.
class NordicLiabilityIncidentRater {
public:
    explicit NordicLiabilityIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityIncidentInput& in) const;
    double rateLevyByRoute(const NordicLiabilityIncidentInput& in) const;
    double rateLevyForTerm(const NordicLiabilityIncidentInput& in) const;
    double rateLevyForPeril(const NordicLiabilityIncidentInput& in) const;
    double rateLevyByClass(const NordicLiabilityIncidentInput& in) const;
    double rateDiscount(const NordicLiabilityIncidentInput& in) const;
    double rateLoading(const NordicLiabilityIncidentInput& in) const;
    double rateLevyByAge(const NordicLiabilityIncidentInput& in) const;
    double rateBrokerageForTerm(const NordicLiabilityIncidentInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityIncidentInput& in) const;
    double rateReserveByAge(const NordicLiabilityIncidentInput& in) const;
    double rateReserveForPeril(const NordicLiabilityIncidentInput& in) const;
    double rateSurchargeByClass(const NordicLiabilityIncidentInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityIncidentInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
