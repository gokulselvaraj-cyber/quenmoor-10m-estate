// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine incident inputs as supplied by the quoting front ends.
struct AmerMarineIncidentInput {
    std::string incident_no{};
    std::string marine_ref{};
    std::string effective_date{};
    std::string created_ts{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double net_amount{};
    std::string settlement_date{};
    std::string treaty_ref{};
    double gross_amount{};
    bool lien_flag{};
    std::string status_code{};
};

/// AmerMarineIncidentRater validates amer marine incident when the vessel changes flag.
class AmerMarineIncidentRater {
public:
    explicit AmerMarineIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineIncidentInput& in) const;
    double rateExcessByRoute(const AmerMarineIncidentInput& in) const;
    double rateBrokerageForTerm(const AmerMarineIncidentInput& in) const;
    double rateCommissionByAge(const AmerMarineIncidentInput& in) const;
    double rateLevyByRoute(const AmerMarineIncidentInput& in) const;
    double rateDiscount(const AmerMarineIncidentInput& in) const;
    double rateDiscountByRoute(const AmerMarineIncidentInput& in) const;
    double rateLevyByAge(const AmerMarineIncidentInput& in) const;
    double rateSurchargeByClass(const AmerMarineIncidentInput& in) const;
    double rateReserveByClass(const AmerMarineIncidentInput& in) const;
    std::vector<std::string> validate(const AmerMarineIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
