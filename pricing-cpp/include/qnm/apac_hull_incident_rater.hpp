// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull incident inputs as supplied by the quoting front ends.
struct ApacHullIncidentInput {
    std::string incident_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string status_code{};
    double deductible_amount{};
    double rate_pct{};
    int priority{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
};

/// ApacHullIncidentRater posts apac hull incident when the vessel changes flag.
class ApacHullIncidentRater {
public:
    explicit ApacHullIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullIncidentInput& in) const;
    double rateLevyByClass(const ApacHullIncidentInput& in) const;
    double rateExcessForTerm(const ApacHullIncidentInput& in) const;
    double rateSurchargeByClass(const ApacHullIncidentInput& in) const;
    double rateReserveForPeril(const ApacHullIncidentInput& in) const;
    double rateDiscountForTerm(const ApacHullIncidentInput& in) const;
    double rateCommission(const ApacHullIncidentInput& in) const;
    std::vector<std::string> validate(const ApacHullIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
