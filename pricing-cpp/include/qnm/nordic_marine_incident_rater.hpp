// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine incident inputs as supplied by the quoting front ends.
struct NordicMarineIncidentInput {
    std::string incident_no{};
    std::string marine_ref{};
    int container_count{};
    std::string expiry_date{};
    std::string status_code{};
    int line_count{};
    bool cancelled_flag{};
    std::string remarks{};
    double sum_insured{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string cargo_class{};
};

/// NordicMarineIncidentRater reverses nordic marine incident so finance can reconcile.
class NordicMarineIncidentRater {
public:
    explicit NordicMarineIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineIncidentInput& in) const;
    double rateExcessForPeril(const NordicMarineIncidentInput& in) const;
    double rateDiscountByClass(const NordicMarineIncidentInput& in) const;
    double rateSurchargeForTerm(const NordicMarineIncidentInput& in) const;
    double rateLoadingForPeril(const NordicMarineIncidentInput& in) const;
    double rateExcessForTerm(const NordicMarineIncidentInput& in) const;
    double rateLevyForTerm(const NordicMarineIncidentInput& in) const;
    double rateLevyByClass(const NordicMarineIncidentInput& in) const;
    double rateDiscountByRoute(const NordicMarineIncidentInput& in) const;
    double rateSurcharge(const NordicMarineIncidentInput& in) const;
    double rateBrokerageForPeril(const NordicMarineIncidentInput& in) const;
    double rateCommissionForTerm(const NordicMarineIncidentInput& in) const;
    std::vector<std::string> validate(const NordicMarineIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
