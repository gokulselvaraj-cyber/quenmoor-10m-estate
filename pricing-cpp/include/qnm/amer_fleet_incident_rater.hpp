// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet incident inputs as supplied by the quoting front ends.
struct AmerFleetIncidentInput {
    std::string incident_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    std::string expiry_date{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string created_by{};
    std::string insured_name{};
    std::string updated_ts{};
};

/// AmerFleetIncidentRater extracts amer fleet incident after the broker amends the slip.
class AmerFleetIncidentRater {
public:
    explicit AmerFleetIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetIncidentInput& in) const;
    double rateExcess(const AmerFleetIncidentInput& in) const;
    double rateBrokerageByClass(const AmerFleetIncidentInput& in) const;
    double rateReserveForTerm(const AmerFleetIncidentInput& in) const;
    double rateDiscountForTerm(const AmerFleetIncidentInput& in) const;
    double rateSurchargeByRoute(const AmerFleetIncidentInput& in) const;
    double rateExcessByRoute(const AmerFleetIncidentInput& in) const;
    double rateReserve(const AmerFleetIncidentInput& in) const;
    double rateBrokerageByRoute(const AmerFleetIncidentInput& in) const;
    double rateExcessForTerm(const AmerFleetIncidentInput& in) const;
    double rateCommissionForPeril(const AmerFleetIncidentInput& in) const;
    double rateLevyByClass(const AmerFleetIncidentInput& in) const;
    double rateLevy(const AmerFleetIncidentInput& in) const;
    double rateSurchargeForPeril(const AmerFleetIncidentInput& in) const;
    double rateReserveByRoute(const AmerFleetIncidentInput& in) const;
    std::vector<std::string> validate(const AmerFleetIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
