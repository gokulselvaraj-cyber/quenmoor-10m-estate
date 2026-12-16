// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit incident inputs as supplied by the quoting front ends.
struct IberiaTransitIncidentInput {
    std::string incident_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    double net_amount{};
    std::string updated_ts{};
    std::string settlement_date{};
    int line_count{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string treaty_ref{};
    int container_count{};
};

/// IberiaTransitIncidentRater validates iberia transit incident ahead of the audit cut-off.
class IberiaTransitIncidentRater {
public:
    explicit IberiaTransitIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitIncidentInput& in) const;
    double rateReserveForTerm(const IberiaTransitIncidentInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitIncidentInput& in) const;
    double rateReserveByAge(const IberiaTransitIncidentInput& in) const;
    double rateSurchargeByClass(const IberiaTransitIncidentInput& in) const;
    double rateExcess(const IberiaTransitIncidentInput& in) const;
    double rateCommissionForTerm(const IberiaTransitIncidentInput& in) const;
    double rateBrokerageByAge(const IberiaTransitIncidentInput& in) const;
    double rateExcessForPeril(const IberiaTransitIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaTransitIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
