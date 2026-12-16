// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker incident inputs as supplied by the quoting front ends.
struct NordicBrokerIncidentInput {
    std::string incident_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double rate_pct{};
    int quantity{};
    std::string contact_email{};
    std::string updated_ts{};
    double tax_amount{};
    double gross_weight_kg{};
};

/// NordicBrokerIncidentRater flags nordic broker incident before it reaches the ledger.
class NordicBrokerIncidentRater {
public:
    explicit NordicBrokerIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerIncidentInput& in) const;
    double rateBrokerageForPeril(const NordicBrokerIncidentInput& in) const;
    double rateLoadingForPeril(const NordicBrokerIncidentInput& in) const;
    double rateReserveByRoute(const NordicBrokerIncidentInput& in) const;
    double rateSurcharge(const NordicBrokerIncidentInput& in) const;
    double rateExcess(const NordicBrokerIncidentInput& in) const;
    double rateSurchargeByAge(const NordicBrokerIncidentInput& in) const;
    double rateSurchargeByRoute(const NordicBrokerIncidentInput& in) const;
    double rateCommissionForPeril(const NordicBrokerIncidentInput& in) const;
    double rateReserveForTerm(const NordicBrokerIncidentInput& in) const;
    double rateLevyForTerm(const NordicBrokerIncidentInput& in) const;
    double rateDiscountByAge(const NordicBrokerIncidentInput& in) const;
    double rateBrokerageByAge(const NordicBrokerIncidentInput& in) const;
    double rateReserveForPeril(const NordicBrokerIncidentInput& in) const;
    std::vector<std::string> validate(const NordicBrokerIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
