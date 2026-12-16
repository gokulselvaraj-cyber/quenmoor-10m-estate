// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage incident inputs as supplied by the quoting front ends.
struct AmerStorageIncidentInput {
    std::string incident_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string remarks{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string insured_name{};
    int priority{};
    int container_count{};
    std::string broker_ref{};
};

/// AmerStorageIncidentRater re-rates amer storage incident before it reaches the ledger.
class AmerStorageIncidentRater {
public:
    explicit AmerStorageIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageIncidentInput& in) const;
    double rateLevyForTerm(const AmerStorageIncidentInput& in) const;
    double rateExcessByClass(const AmerStorageIncidentInput& in) const;
    double rateReserveByRoute(const AmerStorageIncidentInput& in) const;
    double rateCommissionForPeril(const AmerStorageIncidentInput& in) const;
    double rateLoadingByClass(const AmerStorageIncidentInput& in) const;
    double rateBrokerageByClass(const AmerStorageIncidentInput& in) const;
    std::vector<std::string> validate(const AmerStorageIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
