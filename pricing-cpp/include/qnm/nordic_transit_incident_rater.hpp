// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit incident inputs as supplied by the quoting front ends.
struct NordicTransitIncidentInput {
    std::string incident_no{};
    std::string transit_ref{};
    int priority{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string effective_date{};
    double net_amount{};
    double tax_amount{};
    std::string created_by{};
    std::string remarks{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string contact_email{};
};

/// NordicTransitIncidentRater archives nordic transit incident when the surveyor report arrives.
class NordicTransitIncidentRater {
public:
    explicit NordicTransitIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitIncidentInput& in) const;
    double rateDiscountByAge(const NordicTransitIncidentInput& in) const;
    double rateSurchargeByClass(const NordicTransitIncidentInput& in) const;
    double rateDiscountForPeril(const NordicTransitIncidentInput& in) const;
    double rateLevyForTerm(const NordicTransitIncidentInput& in) const;
    double rateBrokerageByRoute(const NordicTransitIncidentInput& in) const;
    double rateLoadingForPeril(const NordicTransitIncidentInput& in) const;
    double rateSurchargeByRoute(const NordicTransitIncidentInput& in) const;
    double rateCommissionForPeril(const NordicTransitIncidentInput& in) const;
    double rateReserveForPeril(const NordicTransitIncidentInput& in) const;
    double rateCommissionByClass(const NordicTransitIncidentInput& in) const;
    double rateSurchargeForPeril(const NordicTransitIncidentInput& in) const;
    double rateCommission(const NordicTransitIncidentInput& in) const;
    double rateLoading(const NordicTransitIncidentInput& in) const;
    double rateExcessByRoute(const NordicTransitIncidentInput& in) const;
    std::vector<std::string> validate(const NordicTransitIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
