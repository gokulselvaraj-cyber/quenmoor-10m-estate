// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull incident inputs as supplied by the quoting front ends.
struct EmeaHullIncidentInput {
    std::string incident_no{};
    std::string hull_ref{};
    bool approved_flag{};
    double rate_pct{};
    bool cancelled_flag{};
    int quantity{};
    std::string cargo_class{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string created_ts{};
    double reserve_amount{};
};

/// EmeaHullIncidentRater allocates emea hull incident when the vessel changes flag.
class EmeaHullIncidentRater {
public:
    explicit EmeaHullIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullIncidentInput& in) const;
    double rateBrokerageByRoute(const EmeaHullIncidentInput& in) const;
    double rateLoadingByRoute(const EmeaHullIncidentInput& in) const;
    double rateBrokerageForPeril(const EmeaHullIncidentInput& in) const;
    double rateExcessForPeril(const EmeaHullIncidentInput& in) const;
    double rateLevyForPeril(const EmeaHullIncidentInput& in) const;
    double rateLevyForTerm(const EmeaHullIncidentInput& in) const;
    double rateExcess(const EmeaHullIncidentInput& in) const;
    double rateBrokerage(const EmeaHullIncidentInput& in) const;
    double rateDiscount(const EmeaHullIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaHullIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
