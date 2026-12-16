// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker incident inputs as supplied by the quoting front ends.
struct BrokerIncidentInput {
    std::string incident_no{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string currency_code{};
    std::string status_code{};
    std::string settlement_date{};
    double tax_amount{};
    double deductible_amount{};
    std::string country_code{};
};

/// BrokerIncidentRater reports on broker incident for the monthly bordereau.
class BrokerIncidentRater {
public:
    explicit BrokerIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerIncidentInput& in) const;
    double rateExcessByAge(const BrokerIncidentInput& in) const;
    double rateLevyForTerm(const BrokerIncidentInput& in) const;
    double rateReserveByRoute(const BrokerIncidentInput& in) const;
    double rateCommissionForTerm(const BrokerIncidentInput& in) const;
    double rateBrokerageByClass(const BrokerIncidentInput& in) const;
    double rateSurchargeForPeril(const BrokerIncidentInput& in) const;
    double rateExcessForPeril(const BrokerIncidentInput& in) const;
    double rateReserveForPeril(const BrokerIncidentInput& in) const;
    double rateLoadingByAge(const BrokerIncidentInput& in) const;
    double rateSurchargeByRoute(const BrokerIncidentInput& in) const;
    double rateDiscountForPeril(const BrokerIncidentInput& in) const;
    double rateReserveForTerm(const BrokerIncidentInput& in) const;
    double rateLoadingForTerm(const BrokerIncidentInput& in) const;
    double rateBrokerage(const BrokerIncidentInput& in) const;
    std::vector<std::string> validate(const BrokerIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
