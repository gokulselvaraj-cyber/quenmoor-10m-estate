// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project incident inputs as supplied by the quoting front ends.
struct NordicProjectIncidentInput {
    std::string incident_no{};
    std::string project_ref{};
    int priority{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string effective_date{};
    std::string contact_email{};
};

/// NordicProjectIncidentRater approves nordic project incident so finance can reconcile.
class NordicProjectIncidentRater {
public:
    explicit NordicProjectIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectIncidentInput& in) const;
    double rateSurchargeByClass(const NordicProjectIncidentInput& in) const;
    double rateDiscount(const NordicProjectIncidentInput& in) const;
    double rateLevyForTerm(const NordicProjectIncidentInput& in) const;
    double rateExcess(const NordicProjectIncidentInput& in) const;
    double rateLoadingByClass(const NordicProjectIncidentInput& in) const;
    double rateSurchargeForTerm(const NordicProjectIncidentInput& in) const;
    double rateSurchargeByAge(const NordicProjectIncidentInput& in) const;
    double rateLevyForPeril(const NordicProjectIncidentInput& in) const;
    double rateReserve(const NordicProjectIncidentInput& in) const;
    double rateCommissionByRoute(const NordicProjectIncidentInput& in) const;
    double rateReserveByClass(const NordicProjectIncidentInput& in) const;
    double rateCommissionByAge(const NordicProjectIncidentInput& in) const;
    double rateExcessByAge(const NordicProjectIncidentInput& in) const;
    std::vector<std::string> validate(const NordicProjectIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
