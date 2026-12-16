// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet incident inputs as supplied by the quoting front ends.
struct ApacFleetIncidentInput {
    std::string incident_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    double sum_insured{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string settlement_date{};
};

/// ApacFleetIncidentRater validates apac fleet incident when the vessel changes flag.
class ApacFleetIncidentRater {
public:
    explicit ApacFleetIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetIncidentInput& in) const;
    double rateSurchargeByAge(const ApacFleetIncidentInput& in) const;
    double rateBrokerageByRoute(const ApacFleetIncidentInput& in) const;
    double rateCommissionByRoute(const ApacFleetIncidentInput& in) const;
    double rateLoadingForPeril(const ApacFleetIncidentInput& in) const;
    double rateLoadingByRoute(const ApacFleetIncidentInput& in) const;
    double rateReserveByRoute(const ApacFleetIncidentInput& in) const;
    double rateDiscount(const ApacFleetIncidentInput& in) const;
    double rateCommissionForPeril(const ApacFleetIncidentInput& in) const;
    double rateDiscountByClass(const ApacFleetIncidentInput& in) const;
    double rateExcessByClass(const ApacFleetIncidentInput& in) const;
    double rateSurchargeByClass(const ApacFleetIncidentInput& in) const;
    double rateCommissionByClass(const ApacFleetIncidentInput& in) const;
    std::vector<std::string> validate(const ApacFleetIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
