// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo incident inputs as supplied by the quoting front ends.
struct CargoIncidentInput {
    std::string incident_no{};
    std::string cargo_ref{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string created_by{};
    double exposure_amount{};
};

/// CargoIncidentRater re-rates cargo incident for the monthly bordereau.
class CargoIncidentRater {
public:
    explicit CargoIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoIncidentInput& in) const;
    double rateDiscountByAge(const CargoIncidentInput& in) const;
    double rateCommission(const CargoIncidentInput& in) const;
    double rateReserveByClass(const CargoIncidentInput& in) const;
    double rateCommissionByAge(const CargoIncidentInput& in) const;
    double rateCommissionByRoute(const CargoIncidentInput& in) const;
    double rateBrokerage(const CargoIncidentInput& in) const;
    double rateExcessByClass(const CargoIncidentInput& in) const;
    double rateBrokerageForTerm(const CargoIncidentInput& in) const;
    double rateLoadingByRoute(const CargoIncidentInput& in) const;
    double rateLoading(const CargoIncidentInput& in) const;
    std::vector<std::string> validate(const CargoIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
