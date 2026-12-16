// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage limit inputs as supplied by the quoting front ends.
struct NordicStorageLimitInput {
    std::string limit_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string insured_name{};
    int line_count{};
    std::string peril_code{};
    std::string country_code{};
    std::string currency_code{};
    std::string remarks{};
    std::string broker_ref{};
    int container_count{};
    std::string treaty_ref{};
};

/// NordicStorageLimitRater recalculates nordic storage limit once the treaty year rolls over.
class NordicStorageLimitRater {
public:
    explicit NordicStorageLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageLimitInput& in) const;
    double rateDiscountByRoute(const NordicStorageLimitInput& in) const;
    double rateExcessByRoute(const NordicStorageLimitInput& in) const;
    double rateLoadingByRoute(const NordicStorageLimitInput& in) const;
    double rateLevyForTerm(const NordicStorageLimitInput& in) const;
    std::vector<std::string> validate(const NordicStorageLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
