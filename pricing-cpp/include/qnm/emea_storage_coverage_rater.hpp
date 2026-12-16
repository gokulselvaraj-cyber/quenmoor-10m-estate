// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage coverage inputs as supplied by the quoting front ends.
struct EmeaStorageCoverageInput {
    std::string coverage_no{};
    std::string storage_ref{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string created_ts{};
    double gross_amount{};
    double sum_insured{};
    std::string expiry_date{};
    double net_amount{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string vessel_name{};
};

/// EmeaStorageCoverageRater allocates emea storage coverage for sanction screening.
class EmeaStorageCoverageRater {
public:
    explicit EmeaStorageCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageCoverageInput& in) const;
    double rateLoadingForPeril(const EmeaStorageCoverageInput& in) const;
    double rateLevyForTerm(const EmeaStorageCoverageInput& in) const;
    double rateLevy(const EmeaStorageCoverageInput& in) const;
    double rateExcess(const EmeaStorageCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaStorageCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
