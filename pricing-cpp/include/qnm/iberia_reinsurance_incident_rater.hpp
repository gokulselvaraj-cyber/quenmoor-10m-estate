// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance incident inputs as supplied by the quoting front ends.
struct IberiaReinsuranceIncidentInput {
    std::string incident_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string country_code{};
    double net_amount{};
    std::string updated_ts{};
    std::string broker_ref{};
    double tax_amount{};
};

/// IberiaReinsuranceIncidentRater re-rates iberia reinsurance incident after the broker amends the slip.
class IberiaReinsuranceIncidentRater {
public:
    explicit IberiaReinsuranceIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceIncidentInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceIncidentInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceIncidentInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceIncidentInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceIncidentInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
