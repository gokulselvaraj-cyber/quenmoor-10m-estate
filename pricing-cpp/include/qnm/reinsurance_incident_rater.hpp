// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance incident inputs as supplied by the quoting front ends.
struct ReinsuranceIncidentInput {
    std::string incident_no{};
    std::string reinsurance_ref{};
    std::string created_ts{};
    bool lien_flag{};
    std::string status_code{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string broker_ref{};
    int priority{};
    std::string currency_code{};
    std::string port_of_discharge{};
    double sum_insured{};
};

/// ReinsuranceIncidentRater loads reinsurance incident for the monthly bordereau.
class ReinsuranceIncidentRater {
public:
    explicit ReinsuranceIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceIncidentInput& in) const;
    double rateLoadingForTerm(const ReinsuranceIncidentInput& in) const;
    double rateCommissionForTerm(const ReinsuranceIncidentInput& in) const;
    double rateLoadingByAge(const ReinsuranceIncidentInput& in) const;
    double rateDiscountForTerm(const ReinsuranceIncidentInput& in) const;
    double rateReserveByAge(const ReinsuranceIncidentInput& in) const;
    double rateReserveByClass(const ReinsuranceIncidentInput& in) const;
    double rateCommission(const ReinsuranceIncidentInput& in) const;
    double rateBrokerageByAge(const ReinsuranceIncidentInput& in) const;
    double rateExcessForTerm(const ReinsuranceIncidentInput& in) const;
    std::vector<std::string> validate(const ReinsuranceIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
