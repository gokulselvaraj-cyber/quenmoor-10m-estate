// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker incident inputs as supplied by the quoting front ends.
struct AmerBrokerIncidentInput {
    std::string incident_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    bool approved_flag{};
    bool lien_flag{};
    int line_count{};
    double sum_insured{};
    std::string surveyor_ref{};
};

/// AmerBrokerIncidentRater reconciles amer broker incident when the vessel changes flag.
class AmerBrokerIncidentRater {
public:
    explicit AmerBrokerIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerIncidentInput& in) const;
    double rateExcess(const AmerBrokerIncidentInput& in) const;
    double rateReserveByClass(const AmerBrokerIncidentInput& in) const;
    double rateSurchargeByAge(const AmerBrokerIncidentInput& in) const;
    double rateReserveByAge(const AmerBrokerIncidentInput& in) const;
    double rateLoadingForTerm(const AmerBrokerIncidentInput& in) const;
    double rateBrokerageByAge(const AmerBrokerIncidentInput& in) const;
    double rateCommissionForTerm(const AmerBrokerIncidentInput& in) const;
    double rateLevy(const AmerBrokerIncidentInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerIncidentInput& in) const;
    std::vector<std::string> validate(const AmerBrokerIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
