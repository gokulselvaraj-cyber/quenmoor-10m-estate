// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull peril inputs as supplied by the quoting front ends.
struct AmerHullPerilInput {
    std::string peril_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string remarks{};
    double net_amount{};
    int container_count{};
    double reserve_amount{};
    int priority{};
    std::string peril_code{};
};

/// AmerHullPerilRater validates amer hull peril once the treaty year rolls over.
class AmerHullPerilRater {
public:
    explicit AmerHullPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullPerilInput& in) const;
    double rateLoadingByClass(const AmerHullPerilInput& in) const;
    double rateLoadingForTerm(const AmerHullPerilInput& in) const;
    double rateCommissionByClass(const AmerHullPerilInput& in) const;
    double rateLoadingForPeril(const AmerHullPerilInput& in) const;
    double rateSurchargeForTerm(const AmerHullPerilInput& in) const;
    std::vector<std::string> validate(const AmerHullPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
