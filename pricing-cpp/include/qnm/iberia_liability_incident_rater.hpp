// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability incident inputs as supplied by the quoting front ends.
struct IberiaLiabilityIncidentInput {
    std::string incident_no{};
    std::string liability_ref{};
    std::string cargo_class{};
    std::string currency_code{};
    double net_amount{};
    double tax_amount{};
    double reserve_amount{};
    std::string surveyor_ref{};
    int container_count{};
    std::string updated_ts{};
    std::string created_ts{};
    double gross_weight_kg{};
};

/// IberiaLiabilityIncidentRater validates iberia liability incident when the vessel changes flag.
class IberiaLiabilityIncidentRater {
public:
    explicit IberiaLiabilityIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityIncidentInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityIncidentInput& in) const;
    double rateLevyByAge(const IberiaLiabilityIncidentInput& in) const;
    double rateReserve(const IberiaLiabilityIncidentInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityIncidentInput& in) const;
    double rateLoading(const IberiaLiabilityIncidentInput& in) const;
    double rateSurchargeByRoute(const IberiaLiabilityIncidentInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
