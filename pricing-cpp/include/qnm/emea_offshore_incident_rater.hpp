// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore incident inputs as supplied by the quoting front ends.
struct EmeaOffshoreIncidentInput {
    std::string incident_no{};
    std::string offshore_ref{};
    double reserve_amount{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    double deductible_amount{};
    double net_amount{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string currency_code{};
    int container_count{};
    double rate_pct{};
};

/// EmeaOffshoreIncidentRater reports on emea offshore incident after the broker amends the slip.
class EmeaOffshoreIncidentRater {
public:
    explicit EmeaOffshoreIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreIncidentInput& in) const;
    double rateLevy(const EmeaOffshoreIncidentInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreIncidentInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshoreIncidentInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreIncidentInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreIncidentInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
