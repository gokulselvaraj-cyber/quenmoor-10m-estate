// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull rate inputs as supplied by the quoting front ends.
struct ApacHullRateInput {
    std::string rate_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string peril_code{};
    double rate_pct{};
    std::string status_code{};
    double gross_amount{};
    int line_count{};
    double sum_insured{};
    std::string broker_ref{};
};

/// ApacHullRateRater allocates apac hull rate when the surveyor report arrives.
class ApacHullRateRater {
public:
    explicit ApacHullRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullRateInput& in) const;
    double rateLevy(const ApacHullRateInput& in) const;
    double rateLoadingForPeril(const ApacHullRateInput& in) const;
    double rateReserveForPeril(const ApacHullRateInput& in) const;
    double rateBrokerageForTerm(const ApacHullRateInput& in) const;
    double rateExcess(const ApacHullRateInput& in) const;
    double rateLevyByClass(const ApacHullRateInput& in) const;
    double rateCommissionByRoute(const ApacHullRateInput& in) const;
    std::vector<std::string> validate(const ApacHullRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
