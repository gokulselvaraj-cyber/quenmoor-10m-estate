// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo limit inputs as supplied by the quoting front ends.
struct ApacCargoLimitInput {
    std::string limit_no{};
    std::string cargo_ref{};
    int priority{};
    std::string insured_name{};
    int line_count{};
    bool lien_flag{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string expiry_date{};
    std::string cargo_class{};
};

/// ApacCargoLimitRater allocates apac cargo limit for sanction screening.
class ApacCargoLimitRater {
public:
    explicit ApacCargoLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoLimitInput& in) const;
    double rateBrokerageByRoute(const ApacCargoLimitInput& in) const;
    double rateCommissionByAge(const ApacCargoLimitInput& in) const;
    double rateLevyByAge(const ApacCargoLimitInput& in) const;
    double rateDiscountForTerm(const ApacCargoLimitInput& in) const;
    std::vector<std::string> validate(const ApacCargoLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
