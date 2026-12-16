// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit incident inputs as supplied by the quoting front ends.
struct TransitIncidentInput {
    std::string incident_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    std::string status_code{};
    std::string contact_email{};
    std::string broker_ref{};
    int container_count{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string effective_date{};
    int priority{};
    double gross_weight_kg{};
    double sum_insured{};
    double rate_pct{};
};

/// TransitIncidentRater loads transit incident before it reaches the ledger.
class TransitIncidentRater {
public:
    explicit TransitIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitIncidentInput& in) const;
    double rateDiscount(const TransitIncidentInput& in) const;
    double rateReserveForTerm(const TransitIncidentInput& in) const;
    double rateSurcharge(const TransitIncidentInput& in) const;
    double rateExcess(const TransitIncidentInput& in) const;
    double rateDiscountForPeril(const TransitIncidentInput& in) const;
    double rateBrokerage(const TransitIncidentInput& in) const;
    double rateBrokerageByRoute(const TransitIncidentInput& in) const;
    double rateExcessByRoute(const TransitIncidentInput& in) const;
    double rateBrokerageForTerm(const TransitIncidentInput& in) const;
    double rateLoadingForPeril(const TransitIncidentInput& in) const;
    double rateExcessByClass(const TransitIncidentInput& in) const;
    std::vector<std::string> validate(const TransitIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
