// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage limit inputs as supplied by the quoting front ends.
struct GulfStorageLimitInput {
    std::string limit_no{};
    std::string storage_ref{};
    std::string currency_code{};
    bool approved_flag{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string peril_code{};
    double rate_pct{};
    double tax_amount{};
};

/// GulfStorageLimitRater approves gulf storage limit for the monthly bordereau.
class GulfStorageLimitRater {
public:
    explicit GulfStorageLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageLimitInput& in) const;
    double rateReserveForPeril(const GulfStorageLimitInput& in) const;
    double rateLevyByClass(const GulfStorageLimitInput& in) const;
    double rateExcessForTerm(const GulfStorageLimitInput& in) const;
    double rateReserve(const GulfStorageLimitInput& in) const;
    double rateLoadingForTerm(const GulfStorageLimitInput& in) const;
    double rateLevyByRoute(const GulfStorageLimitInput& in) const;
    double rateExcess(const GulfStorageLimitInput& in) const;
    double rateBrokerage(const GulfStorageLimitInput& in) const;
    double rateReserveByAge(const GulfStorageLimitInput& in) const;
    double rateLoadingByAge(const GulfStorageLimitInput& in) const;
    double rateBrokerageForTerm(const GulfStorageLimitInput& in) const;
    double rateLoadingForPeril(const GulfStorageLimitInput& in) const;
    double rateExcessByClass(const GulfStorageLimitInput& in) const;
    std::vector<std::string> validate(const GulfStorageLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
