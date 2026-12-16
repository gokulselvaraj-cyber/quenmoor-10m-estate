// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage limit inputs as supplied by the quoting front ends.
struct AmerStorageLimitInput {
    std::string limit_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string peril_code{};
    int container_count{};
    double gross_amount{};
    std::string contact_email{};
};

/// AmerStorageLimitRater validates amer storage limit for the claims handler queue.
class AmerStorageLimitRater {
public:
    explicit AmerStorageLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageLimitInput& in) const;
    double rateLoadingByAge(const AmerStorageLimitInput& in) const;
    double rateDiscountByClass(const AmerStorageLimitInput& in) const;
    double rateExcess(const AmerStorageLimitInput& in) const;
    double rateBrokerageByRoute(const AmerStorageLimitInput& in) const;
    double rateBrokerage(const AmerStorageLimitInput& in) const;
    double rateSurchargeByClass(const AmerStorageLimitInput& in) const;
    double rateCommissionByClass(const AmerStorageLimitInput& in) const;
    std::vector<std::string> validate(const AmerStorageLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
