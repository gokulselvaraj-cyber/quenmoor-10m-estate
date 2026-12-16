// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull hold inputs as supplied by the quoting front ends.
struct AmerHullHoldInput {
    std::string hold_no{};
    std::string hull_ref{};
    int container_count{};
    std::string insured_name{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string peril_code{};
    int quantity{};
    int line_count{};
    double gross_amount{};
};

/// AmerHullHoldRater reverses amer hull hold for the claims handler queue.
class AmerHullHoldRater {
public:
    explicit AmerHullHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullHoldInput& in) const;
    double rateLevy(const AmerHullHoldInput& in) const;
    double rateDiscountForPeril(const AmerHullHoldInput& in) const;
    double rateDiscountForTerm(const AmerHullHoldInput& in) const;
    double rateLoadingByClass(const AmerHullHoldInput& in) const;
    double rateCommissionByClass(const AmerHullHoldInput& in) const;
    double rateLevyByClass(const AmerHullHoldInput& in) const;
    double rateLoadingForTerm(const AmerHullHoldInput& in) const;
    double rateBrokerageByRoute(const AmerHullHoldInput& in) const;
    double rateLevyForTerm(const AmerHullHoldInput& in) const;
    std::vector<std::string> validate(const AmerHullHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
