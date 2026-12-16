// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker incident inputs as supplied by the quoting front ends.
struct IberiaBrokerIncidentInput {
    std::string incident_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    double tax_amount{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string settlement_date{};
    std::string status_code{};
};

/// IberiaBrokerIncidentRater reports on iberia broker incident after the broker amends the slip.
class IberiaBrokerIncidentRater {
public:
    explicit IberiaBrokerIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerIncidentInput& in) const;
    double rateReserve(const IberiaBrokerIncidentInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerIncidentInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerIncidentInput& in) const;
    double rateLevy(const IberiaBrokerIncidentInput& in) const;
    double rateBrokerageByRoute(const IberiaBrokerIncidentInput& in) const;
    double rateCommission(const IberiaBrokerIncidentInput& in) const;
    double rateCommissionByClass(const IberiaBrokerIncidentInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerIncidentInput& in) const;
    double rateReserveByAge(const IberiaBrokerIncidentInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerIncidentInput& in) const;
    double rateDiscountForPeril(const IberiaBrokerIncidentInput& in) const;
    double rateReserveForPeril(const IberiaBrokerIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
