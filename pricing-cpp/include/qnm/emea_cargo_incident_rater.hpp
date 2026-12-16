// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo incident inputs as supplied by the quoting front ends.
struct EmeaCargoIncidentInput {
    std::string incident_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    double net_amount{};
    std::string insured_name{};
    std::string status_code{};
    int container_count{};
    int quantity{};
    std::string surveyor_ref{};
    bool approved_flag{};
    int line_count{};
    std::string created_by{};
    std::string peril_code{};
    double reserve_amount{};
};

/// EmeaCargoIncidentRater validates emea cargo incident when the surveyor report arrives.
class EmeaCargoIncidentRater {
public:
    explicit EmeaCargoIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoIncidentInput& in) const;
    double rateLoadingForPeril(const EmeaCargoIncidentInput& in) const;
    double rateCommissionForPeril(const EmeaCargoIncidentInput& in) const;
    double rateLoadingForTerm(const EmeaCargoIncidentInput& in) const;
    double rateLoading(const EmeaCargoIncidentInput& in) const;
    double rateLevyForPeril(const EmeaCargoIncidentInput& in) const;
    double rateExcessForPeril(const EmeaCargoIncidentInput& in) const;
    double rateLoadingByAge(const EmeaCargoIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaCargoIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
