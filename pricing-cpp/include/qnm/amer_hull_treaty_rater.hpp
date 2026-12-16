// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull treaty inputs as supplied by the quoting front ends.
struct AmerHullTreatyInput {
    std::string treaty_no{};
    std::string hull_ref{};
    std::string vessel_name{};
    std::string country_code{};
    std::string status_code{};
    std::string expiry_date{};
    bool approved_flag{};
    int priority{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string effective_date{};
    int line_count{};
    double deductible_amount{};
    bool cancelled_flag{};
};

/// AmerHullTreatyRater enriches amer hull treaty for the claims handler queue.
class AmerHullTreatyRater {
public:
    explicit AmerHullTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullTreatyInput& in) const;
    double rateLoadingByClass(const AmerHullTreatyInput& in) const;
    double rateLoadingByAge(const AmerHullTreatyInput& in) const;
    double rateDiscountByRoute(const AmerHullTreatyInput& in) const;
    double rateDiscountForPeril(const AmerHullTreatyInput& in) const;
    double rateCommissionByClass(const AmerHullTreatyInput& in) const;
    double rateExcessByRoute(const AmerHullTreatyInput& in) const;
    double rateLoadingForTerm(const AmerHullTreatyInput& in) const;
    double rateDiscountByAge(const AmerHullTreatyInput& in) const;
    double rateReserve(const AmerHullTreatyInput& in) const;
    double rateCommissionByRoute(const AmerHullTreatyInput& in) const;
    std::vector<std::string> validate(const AmerHullTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
