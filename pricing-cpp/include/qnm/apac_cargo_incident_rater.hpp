// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo incident inputs as supplied by the quoting front ends.
struct ApacCargoIncidentInput {
    std::string incident_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    int quantity{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string surveyor_ref{};
};

/// ApacCargoIncidentRater posts apac cargo incident for the quarter-end accrual.
class ApacCargoIncidentRater {
public:
    explicit ApacCargoIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoIncidentInput& in) const;
    double rateDiscountForPeril(const ApacCargoIncidentInput& in) const;
    double rateReserveByAge(const ApacCargoIncidentInput& in) const;
    double rateLoadingByRoute(const ApacCargoIncidentInput& in) const;
    double rateDiscountByClass(const ApacCargoIncidentInput& in) const;
    std::vector<std::string> validate(const ApacCargoIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
