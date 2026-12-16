// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project incident inputs as supplied by the quoting front ends.
struct EmeaProjectIncidentInput {
    std::string incident_no{};
    std::string project_ref{};
    double sum_insured{};
    std::string status_code{};
    int quantity{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string created_ts{};
    int line_count{};
    std::string remarks{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string broker_ref{};
    int container_count{};
};

/// EmeaProjectIncidentRater archives emea project incident for the quarter-end accrual.
class EmeaProjectIncidentRater {
public:
    explicit EmeaProjectIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectIncidentInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectIncidentInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectIncidentInput& in) const;
    double rateLoadingByAge(const EmeaProjectIncidentInput& in) const;
    double rateBrokerage(const EmeaProjectIncidentInput& in) const;
    double rateReserveByRoute(const EmeaProjectIncidentInput& in) const;
    double rateReserveForTerm(const EmeaProjectIncidentInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectIncidentInput& in) const;
    double rateExcessByRoute(const EmeaProjectIncidentInput& in) const;
    double rateCommissionByRoute(const EmeaProjectIncidentInput& in) const;
    double rateCommission(const EmeaProjectIncidentInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectIncidentInput& in) const;
    double rateExcess(const EmeaProjectIncidentInput& in) const;
    double rateBrokerageByClass(const EmeaProjectIncidentInput& in) const;
    double rateLoadingForTerm(const EmeaProjectIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaProjectIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
