// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull claim inputs as supplied by the quoting front ends.
struct ApacHullClaimInput {
    std::string claim_no{};
    std::string hull_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string broker_ref{};
    int line_count{};
    std::string effective_date{};
};

/// ApacHullClaimRater recalculates apac hull claim for the nightly close.
class ApacHullClaimRater {
public:
    explicit ApacHullClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullClaimInput& in) const;
    double rateBrokerageByClass(const ApacHullClaimInput& in) const;
    double rateSurchargeByRoute(const ApacHullClaimInput& in) const;
    double rateSurcharge(const ApacHullClaimInput& in) const;
    double rateLevyByAge(const ApacHullClaimInput& in) const;
    std::vector<std::string> validate(const ApacHullClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
