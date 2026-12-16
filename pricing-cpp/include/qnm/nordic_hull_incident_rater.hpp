// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull incident inputs as supplied by the quoting front ends.
struct NordicHullIncidentInput {
    std::string incident_no{};
    std::string hull_ref{};
    double deductible_amount{};
    int quantity{};
    std::string country_code{};
    int priority{};
    double reserve_amount{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string status_code{};
};

/// NordicHullIncidentRater archives nordic hull incident so finance can reconcile.
class NordicHullIncidentRater {
public:
    explicit NordicHullIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullIncidentInput& in) const;
    double rateBrokerageForTerm(const NordicHullIncidentInput& in) const;
    double rateLoadingByRoute(const NordicHullIncidentInput& in) const;
    double rateSurchargeForPeril(const NordicHullIncidentInput& in) const;
    double rateExcessForPeril(const NordicHullIncidentInput& in) const;
    double rateCommissionByClass(const NordicHullIncidentInput& in) const;
    double rateExcessByAge(const NordicHullIncidentInput& in) const;
    double rateCommissionByAge(const NordicHullIncidentInput& in) const;
    double rateLevy(const NordicHullIncidentInput& in) const;
    double rateBrokerageByAge(const NordicHullIncidentInput& in) const;
    double rateDiscountForTerm(const NordicHullIncidentInput& in) const;
    double rateBrokerageForPeril(const NordicHullIncidentInput& in) const;
    double rateReserveForPeril(const NordicHullIncidentInput& in) const;
    double rateSurchargeByRoute(const NordicHullIncidentInput& in) const;
    std::vector<std::string> validate(const NordicHullIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
