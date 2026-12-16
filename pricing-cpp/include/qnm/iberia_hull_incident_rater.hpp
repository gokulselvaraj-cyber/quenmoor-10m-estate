// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull incident inputs as supplied by the quoting front ends.
struct IberiaHullIncidentInput {
    std::string incident_no{};
    std::string hull_ref{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    int quantity{};
    std::string country_code{};
    std::string currency_code{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string peril_code{};
    double gross_amount{};
    std::string updated_ts{};
};

/// IberiaHullIncidentRater validates iberia hull incident after the broker amends the slip.
class IberiaHullIncidentRater {
public:
    explicit IberiaHullIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullIncidentInput& in) const;
    double rateExcessByAge(const IberiaHullIncidentInput& in) const;
    double rateDiscountForPeril(const IberiaHullIncidentInput& in) const;
    double rateCommissionForPeril(const IberiaHullIncidentInput& in) const;
    double rateExcessForPeril(const IberiaHullIncidentInput& in) const;
    double rateBrokerage(const IberiaHullIncidentInput& in) const;
    double rateCommission(const IberiaHullIncidentInput& in) const;
    double rateDiscountByRoute(const IberiaHullIncidentInput& in) const;
    double rateLoadingByClass(const IberiaHullIncidentInput& in) const;
    double rateLoadingByRoute(const IberiaHullIncidentInput& in) const;
    double rateLoadingForPeril(const IberiaHullIncidentInput& in) const;
    double rateLevyByAge(const IberiaHullIncidentInput& in) const;
    double rateDiscount(const IberiaHullIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaHullIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
