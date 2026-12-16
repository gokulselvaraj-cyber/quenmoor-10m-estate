// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo incident inputs as supplied by the quoting front ends.
struct AmerCargoIncidentInput {
    std::string incident_no{};
    std::string cargo_ref{};
    std::string peril_code{};
    int line_count{};
    int quantity{};
    double deductible_amount{};
    std::string effective_date{};
    double rate_pct{};
    std::string currency_code{};
    double sum_insured{};
    std::string voyage_ref{};
};

/// AmerCargoIncidentRater approves amer cargo incident for the claims handler queue.
class AmerCargoIncidentRater {
public:
    explicit AmerCargoIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoIncidentInput& in) const;
    double rateSurcharge(const AmerCargoIncidentInput& in) const;
    double rateBrokerageForTerm(const AmerCargoIncidentInput& in) const;
    double rateExcessForPeril(const AmerCargoIncidentInput& in) const;
    double rateLevyByClass(const AmerCargoIncidentInput& in) const;
    double rateReserveForTerm(const AmerCargoIncidentInput& in) const;
    double rateLevy(const AmerCargoIncidentInput& in) const;
    double rateCommissionForTerm(const AmerCargoIncidentInput& in) const;
    double rateBrokerageByRoute(const AmerCargoIncidentInput& in) const;
    double rateBrokerageForPeril(const AmerCargoIncidentInput& in) const;
    double rateSurchargeByAge(const AmerCargoIncidentInput& in) const;
    double rateExcessByRoute(const AmerCargoIncidentInput& in) const;
    double rateLoadingForPeril(const AmerCargoIncidentInput& in) const;
    double rateLoadingByRoute(const AmerCargoIncidentInput& in) const;
    std::vector<std::string> validate(const AmerCargoIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
