// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage accumulation inputs as supplied by the quoting front ends.
struct ApacStorageAccumulationInput {
    std::string accumulation_no{};
    std::string storage_ref{};
    double sum_insured{};
    bool lien_flag{};
    bool approved_flag{};
    int quantity{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    int priority{};
    std::string remarks{};
};

/// ApacStorageAccumulationRater screens apac storage accumulation so finance can reconcile.
class ApacStorageAccumulationRater {
public:
    explicit ApacStorageAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageAccumulationInput& in) const;
    double rateLevyByClass(const ApacStorageAccumulationInput& in) const;
    double rateExcessByAge(const ApacStorageAccumulationInput& in) const;
    double rateReserve(const ApacStorageAccumulationInput& in) const;
    double rateLoadingByClass(const ApacStorageAccumulationInput& in) const;
    double rateBrokerageByRoute(const ApacStorageAccumulationInput& in) const;
    double rateSurchargeByClass(const ApacStorageAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacStorageAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
