// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull incident inputs as supplied by the quoting front ends.
struct AmerHullIncidentInput {
    std::string incident_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string port_of_discharge{};
    int line_count{};
    bool approved_flag{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string port_of_loading{};
};

/// AmerHullIncidentRater validates amer hull incident after the broker amends the slip.
class AmerHullIncidentRater {
public:
    explicit AmerHullIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullIncidentInput& in) const;
    double rateCommissionByRoute(const AmerHullIncidentInput& in) const;
    double rateReserveByRoute(const AmerHullIncidentInput& in) const;
    double rateSurchargeForTerm(const AmerHullIncidentInput& in) const;
    double rateExcessForPeril(const AmerHullIncidentInput& in) const;
    double rateLevyForPeril(const AmerHullIncidentInput& in) const;
    std::vector<std::string> validate(const AmerHullIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
