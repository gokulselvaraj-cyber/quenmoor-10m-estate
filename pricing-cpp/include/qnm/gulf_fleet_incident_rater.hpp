// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet incident inputs as supplied by the quoting front ends.
struct GulfFleetIncidentInput {
    std::string incident_no{};
    std::string fleet_ref{};
    std::string created_by{};
    std::string country_code{};
    bool approved_flag{};
    int priority{};
    std::string updated_ts{};
    std::string remarks{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// GulfFleetIncidentRater validates gulf fleet incident when the surveyor report arrives.
class GulfFleetIncidentRater {
public:
    explicit GulfFleetIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetIncidentInput& in) const;
    double rateCommissionForTerm(const GulfFleetIncidentInput& in) const;
    double rateSurchargeForTerm(const GulfFleetIncidentInput& in) const;
    double rateReserveByClass(const GulfFleetIncidentInput& in) const;
    double rateExcessByRoute(const GulfFleetIncidentInput& in) const;
    double rateLevyByRoute(const GulfFleetIncidentInput& in) const;
    double rateBrokerageForPeril(const GulfFleetIncidentInput& in) const;
    double rateDiscountByRoute(const GulfFleetIncidentInput& in) const;
    double rateBrokerageForTerm(const GulfFleetIncidentInput& in) const;
    double rateCommissionForPeril(const GulfFleetIncidentInput& in) const;
    double rateLoading(const GulfFleetIncidentInput& in) const;
    double rateCommission(const GulfFleetIncidentInput& in) const;
    double rateLevyByClass(const GulfFleetIncidentInput& in) const;
    double rateReserveByRoute(const GulfFleetIncidentInput& in) const;
    double rateDiscount(const GulfFleetIncidentInput& in) const;
    std::vector<std::string> validate(const GulfFleetIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
