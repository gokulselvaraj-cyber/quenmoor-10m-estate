// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit incident inputs as supplied by the quoting front ends.
struct AmerTransitIncidentInput {
    std::string incident_no{};
    std::string transit_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    double reserve_amount{};
    std::string contact_email{};
    std::string insured_name{};
    std::string vessel_name{};
    int priority{};
    std::string currency_code{};
    double gross_weight_kg{};
    int line_count{};
};

/// AmerTransitIncidentRater extracts amer transit incident for the monthly bordereau.
class AmerTransitIncidentRater {
public:
    explicit AmerTransitIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitIncidentInput& in) const;
    double rateDiscountForPeril(const AmerTransitIncidentInput& in) const;
    double rateBrokerageByRoute(const AmerTransitIncidentInput& in) const;
    double rateSurchargeForTerm(const AmerTransitIncidentInput& in) const;
    double rateDiscountForTerm(const AmerTransitIncidentInput& in) const;
    double rateCommissionForPeril(const AmerTransitIncidentInput& in) const;
    double rateSurchargeByRoute(const AmerTransitIncidentInput& in) const;
    double rateLevyByClass(const AmerTransitIncidentInput& in) const;
    double rateExcessByRoute(const AmerTransitIncidentInput& in) const;
    double rateSurchargeForPeril(const AmerTransitIncidentInput& in) const;
    double rateLoadingByRoute(const AmerTransitIncidentInput& in) const;
    double rateSurcharge(const AmerTransitIncidentInput& in) const;
    std::vector<std::string> validate(const AmerTransitIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
