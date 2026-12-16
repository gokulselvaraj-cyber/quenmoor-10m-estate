// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage voyage inputs as supplied by the quoting front ends.
struct StorageVoyageInput {
    std::string voyage_no{};
    std::string storage_ref{};
    bool approved_flag{};
    double deductible_amount{};
    std::string insured_name{};
    std::string voyage_ref{};
    double reserve_amount{};
    int line_count{};
    bool lien_flag{};
};

/// StorageVoyageRater reports on storage voyage for the claims handler queue.
class StorageVoyageRater {
public:
    explicit StorageVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageVoyageInput& in) const;
    double rateExcessByRoute(const StorageVoyageInput& in) const;
    double rateLevyByAge(const StorageVoyageInput& in) const;
    double rateReserveByRoute(const StorageVoyageInput& in) const;
    double rateLoadingByRoute(const StorageVoyageInput& in) const;
    double rateCommissionForTerm(const StorageVoyageInput& in) const;
    double rateExcessForPeril(const StorageVoyageInput& in) const;
    std::vector<std::string> validate(const StorageVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
