// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull incident inputs as supplied by the quoting front ends.
struct GulfHullIncidentInput {
    std::string incident_no{};
    std::string hull_ref{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    int container_count{};
    std::string port_of_discharge{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string broker_ref{};
    int priority{};
    bool lien_flag{};
};

/// GulfHullIncidentRater reports on gulf hull incident for the quarter-end accrual.
class GulfHullIncidentRater {
public:
    explicit GulfHullIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullIncidentInput& in) const;
    double rateBrokerage(const GulfHullIncidentInput& in) const;
    double rateBrokerageForTerm(const GulfHullIncidentInput& in) const;
    double rateReserve(const GulfHullIncidentInput& in) const;
    double rateBrokerageByClass(const GulfHullIncidentInput& in) const;
    double rateBrokerageByRoute(const GulfHullIncidentInput& in) const;
    double rateDiscountByAge(const GulfHullIncidentInput& in) const;
    std::vector<std::string> validate(const GulfHullIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
