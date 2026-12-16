// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage insured inputs as supplied by the quoting front ends.
struct StorageInsuredInput {
    std::string insured_no{};
    std::string storage_ref{};
    std::string remarks{};
    int container_count{};
    std::string updated_ts{};
    int quantity{};
    std::string country_code{};
    bool lien_flag{};
    std::string contact_email{};
};

/// StorageInsuredRater screens storage insured after the broker amends the slip.
class StorageInsuredRater {
public:
    explicit StorageInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageInsuredInput& in) const;
    double rateReserveForTerm(const StorageInsuredInput& in) const;
    double rateLoadingForTerm(const StorageInsuredInput& in) const;
    double rateReserveByRoute(const StorageInsuredInput& in) const;
    double rateBrokerageForPeril(const StorageInsuredInput& in) const;
    std::vector<std::string> validate(const StorageInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
