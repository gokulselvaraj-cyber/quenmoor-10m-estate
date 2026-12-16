// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability incident inputs as supplied by the quoting front ends.
struct ApacLiabilityIncidentInput {
    std::string incident_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string peril_code{};
    double net_amount{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    int line_count{};
    std::string effective_date{};
};

/// ApacLiabilityIncidentRater approves apac liability incident when the surveyor report arrives.
class ApacLiabilityIncidentRater {
public:
    explicit ApacLiabilityIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityIncidentInput& in) const;
    double rateReserveForTerm(const ApacLiabilityIncidentInput& in) const;
    double rateExcessByClass(const ApacLiabilityIncidentInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityIncidentInput& in) const;
    double rateSurcharge(const ApacLiabilityIncidentInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityIncidentInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityIncidentInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityIncidentInput& in) const;
    double rateCommissionByAge(const ApacLiabilityIncidentInput& in) const;
    double rateLevy(const ApacLiabilityIncidentInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
