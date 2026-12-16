// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage renewal inputs as supplied by the quoting front ends.
struct StorageRenewalInput {
    std::string renewal_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    int container_count{};
    std::string updated_ts{};
    std::string voyage_ref{};
    int line_count{};
    std::string treaty_ref{};
    std::string country_code{};
    double rate_pct{};
    double deductible_amount{};
    std::string cargo_class{};
};

/// StorageRenewalRater posts storage renewal when the vessel changes flag.
class StorageRenewalRater {
public:
    explicit StorageRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageRenewalInput& in) const;
    double rateBrokerageForPeril(const StorageRenewalInput& in) const;
    double rateExcessByClass(const StorageRenewalInput& in) const;
    double rateDiscountForPeril(const StorageRenewalInput& in) const;
    double rateLevyForPeril(const StorageRenewalInput& in) const;
    std::vector<std::string> validate(const StorageRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
