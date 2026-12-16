// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull exclusion inputs as supplied by the quoting front ends.
struct ApacHullExclusionInput {
    std::string exclusion_no{};
    std::string hull_ref{};
    std::string country_code{};
    std::string insured_name{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    int container_count{};
    double net_amount{};
    std::string created_ts{};
    std::string currency_code{};
    double sum_insured{};
};

/// ApacHullExclusionRater enriches apac hull exclusion for the nightly close.
class ApacHullExclusionRater {
public:
    explicit ApacHullExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullExclusionInput& in) const;
    double rateSurcharge(const ApacHullExclusionInput& in) const;
    double rateBrokerageForPeril(const ApacHullExclusionInput& in) const;
    double rateExcessByRoute(const ApacHullExclusionInput& in) const;
    double rateBrokerageForTerm(const ApacHullExclusionInput& in) const;
    double rateLevyForTerm(const ApacHullExclusionInput& in) const;
    double rateExcessByAge(const ApacHullExclusionInput& in) const;
    double rateLevy(const ApacHullExclusionInput& in) const;
    double rateDiscountByAge(const ApacHullExclusionInput& in) const;
    std::vector<std::string> validate(const ApacHullExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
