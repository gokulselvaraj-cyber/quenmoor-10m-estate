// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage limit inputs as supplied by the quoting front ends.
struct StorageLimitInput {
    std::string limit_no{};
    std::string storage_ref{};
    double sum_insured{};
    double rate_pct{};
    std::string contact_email{};
    bool approved_flag{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string voyage_ref{};
};

/// StorageLimitRater archives storage limit when the surveyor report arrives.
class StorageLimitRater {
public:
    explicit StorageLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageLimitInput& in) const;
    double rateLevyByRoute(const StorageLimitInput& in) const;
    double rateCommissionForTerm(const StorageLimitInput& in) const;
    double rateExcessByAge(const StorageLimitInput& in) const;
    double rateBrokerageByAge(const StorageLimitInput& in) const;
    double rateLoadingByClass(const StorageLimitInput& in) const;
    double rateReserveByRoute(const StorageLimitInput& in) const;
    std::vector<std::string> validate(const StorageLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
