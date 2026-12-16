// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage adjuster inputs as supplied by the quoting front ends.
struct AmerStorageAdjusterInput {
    std::string adjuster_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    double net_amount{};
    int container_count{};
    std::string remarks{};
    int quantity{};
    int priority{};
    double tax_amount{};
    std::string country_code{};
    double reserve_amount{};
    bool lien_flag{};
};

/// AmerStorageAdjusterRater screens amer storage adjuster after the broker amends the slip.
class AmerStorageAdjusterRater {
public:
    explicit AmerStorageAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageAdjusterInput& in) const;
    double rateLevy(const AmerStorageAdjusterInput& in) const;
    double rateLevyByRoute(const AmerStorageAdjusterInput& in) const;
    double rateReserveForTerm(const AmerStorageAdjusterInput& in) const;
    double rateSurchargeByClass(const AmerStorageAdjusterInput& in) const;
    double rateSurcharge(const AmerStorageAdjusterInput& in) const;
    double rateDiscountByClass(const AmerStorageAdjusterInput& in) const;
    double rateDiscountForTerm(const AmerStorageAdjusterInput& in) const;
    std::vector<std::string> validate(const AmerStorageAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
