// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project incident inputs as supplied by the quoting front ends.
struct ApacProjectIncidentInput {
    std::string incident_no{};
    std::string project_ref{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string expiry_date{};
    int priority{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string created_ts{};
};

/// ApacProjectIncidentRater re-rates apac project incident for the monthly bordereau.
class ApacProjectIncidentRater {
public:
    explicit ApacProjectIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectIncidentInput& in) const;
    double rateExcessForTerm(const ApacProjectIncidentInput& in) const;
    double rateReserveByAge(const ApacProjectIncidentInput& in) const;
    double rateBrokerageForPeril(const ApacProjectIncidentInput& in) const;
    double rateSurchargeByClass(const ApacProjectIncidentInput& in) const;
    double rateReserveForPeril(const ApacProjectIncidentInput& in) const;
    double rateSurchargeByAge(const ApacProjectIncidentInput& in) const;
    double rateLoadingForTerm(const ApacProjectIncidentInput& in) const;
    std::vector<std::string> validate(const ApacProjectIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
