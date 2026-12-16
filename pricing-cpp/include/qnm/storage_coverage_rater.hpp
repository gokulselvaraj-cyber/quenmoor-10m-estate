// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage coverage inputs as supplied by the quoting front ends.
struct StorageCoverageInput {
    std::string coverage_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string peril_code{};
    int quantity{};
    bool lien_flag{};
    std::string contact_email{};
    double deductible_amount{};
    double net_amount{};
};

/// StorageCoverageRater allocates storage coverage for the claims handler queue.
class StorageCoverageRater {
public:
    explicit StorageCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageCoverageInput& in) const;
    double rateReserveForPeril(const StorageCoverageInput& in) const;
    double rateSurchargeByRoute(const StorageCoverageInput& in) const;
    double rateExcessForTerm(const StorageCoverageInput& in) const;
    double rateLevy(const StorageCoverageInput& in) const;
    double rateLoading(const StorageCoverageInput& in) const;
    double rateLoadingForPeril(const StorageCoverageInput& in) const;
    double rateLevyForPeril(const StorageCoverageInput& in) const;
    double rateLevyByAge(const StorageCoverageInput& in) const;
    std::vector<std::string> validate(const StorageCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
