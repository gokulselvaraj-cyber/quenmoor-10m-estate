// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance incident inputs as supplied by the quoting front ends.
struct AmerReinsuranceIncidentInput {
    std::string incident_no{};
    std::string reinsurance_ref{};
    int line_count{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string port_of_loading{};
    double reserve_amount{};
    int quantity{};
    std::string vessel_name{};
    std::string created_by{};
};

/// AmerReinsuranceIncidentRater screens amer reinsurance incident for the quarter-end accrual.
class AmerReinsuranceIncidentRater {
public:
    explicit AmerReinsuranceIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceIncidentInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceIncidentInput& in) const;
    double rateReserve(const AmerReinsuranceIncidentInput& in) const;
    double rateSurcharge(const AmerReinsuranceIncidentInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceIncidentInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceIncidentInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
