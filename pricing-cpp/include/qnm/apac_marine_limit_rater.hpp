// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine limit inputs as supplied by the quoting front ends.
struct ApacMarineLimitInput {
    std::string limit_no{};
    std::string marine_ref{};
    std::string expiry_date{};
    double tax_amount{};
    std::string created_by{};
    std::string created_ts{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    int priority{};
};

/// ApacMarineLimitRater archives apac marine limit for the nightly close.
class ApacMarineLimitRater {
public:
    explicit ApacMarineLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineLimitInput& in) const;
    double rateSurchargeForPeril(const ApacMarineLimitInput& in) const;
    double rateBrokerageByClass(const ApacMarineLimitInput& in) const;
    double rateDiscountByRoute(const ApacMarineLimitInput& in) const;
    double rateCommissionByClass(const ApacMarineLimitInput& in) const;
    double rateLevy(const ApacMarineLimitInput& in) const;
    std::vector<std::string> validate(const ApacMarineLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
