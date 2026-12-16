// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage incident inputs as supplied by the quoting front ends.
struct StorageIncidentInput {
    std::string incident_no{};
    std::string storage_ref{};
    std::string insured_name{};
    double tax_amount{};
    bool approved_flag{};
    std::string created_by{};
    double rate_pct{};
    int quantity{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string created_ts{};
    double deductible_amount{};
};

/// StorageIncidentRater approves storage incident before it reaches the ledger.
class StorageIncidentRater {
public:
    explicit StorageIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageIncidentInput& in) const;
    double rateLoadingByAge(const StorageIncidentInput& in) const;
    double rateLoadingForTerm(const StorageIncidentInput& in) const;
    double rateDiscount(const StorageIncidentInput& in) const;
    double rateLevyForTerm(const StorageIncidentInput& in) const;
    double rateReserveForTerm(const StorageIncidentInput& in) const;
    double rateSurchargeForTerm(const StorageIncidentInput& in) const;
    double rateExcessForTerm(const StorageIncidentInput& in) const;
    std::vector<std::string> validate(const StorageIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
