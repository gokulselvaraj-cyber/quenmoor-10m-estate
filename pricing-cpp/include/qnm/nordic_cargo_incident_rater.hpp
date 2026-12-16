// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo incident inputs as supplied by the quoting front ends.
struct NordicCargoIncidentInput {
    std::string incident_no{};
    std::string cargo_ref{};
    std::string country_code{};
    std::string effective_date{};
    std::string remarks{};
    std::string cargo_class{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string status_code{};
    std::string treaty_ref{};
};

/// NordicCargoIncidentRater approves nordic cargo incident when the vessel changes flag.
class NordicCargoIncidentRater {
public:
    explicit NordicCargoIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoIncidentInput& in) const;
    double rateBrokerageForTerm(const NordicCargoIncidentInput& in) const;
    double rateDiscount(const NordicCargoIncidentInput& in) const;
    double rateSurchargeByClass(const NordicCargoIncidentInput& in) const;
    double rateBrokerageByAge(const NordicCargoIncidentInput& in) const;
    double rateBrokerageByRoute(const NordicCargoIncidentInput& in) const;
    double rateSurchargeForTerm(const NordicCargoIncidentInput& in) const;
    double rateLevyByRoute(const NordicCargoIncidentInput& in) const;
    double rateDiscountByAge(const NordicCargoIncidentInput& in) const;
    double rateLevyByAge(const NordicCargoIncidentInput& in) const;
    double rateSurcharge(const NordicCargoIncidentInput& in) const;
    double rateReserveByClass(const NordicCargoIncidentInput& in) const;
    double rateReserveByRoute(const NordicCargoIncidentInput& in) const;
    double rateSurchargeByRoute(const NordicCargoIncidentInput& in) const;
    double rateCommissionByAge(const NordicCargoIncidentInput& in) const;
    std::vector<std::string> validate(const NordicCargoIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
