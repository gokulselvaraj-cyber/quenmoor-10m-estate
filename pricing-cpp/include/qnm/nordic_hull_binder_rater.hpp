// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull binder inputs as supplied by the quoting front ends.
struct NordicHullBinderInput {
    std::string binder_no{};
    std::string hull_ref{};
    std::string insured_name{};
    int priority{};
    int line_count{};
    int container_count{};
    double deductible_amount{};
    double tax_amount{};
    bool cancelled_flag{};
};

/// NordicHullBinderRater reconciles nordic hull binder when the surveyor report arrives.
class NordicHullBinderRater {
public:
    explicit NordicHullBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullBinderInput& in) const;
    double rateSurchargeForTerm(const NordicHullBinderInput& in) const;
    double rateDiscountByRoute(const NordicHullBinderInput& in) const;
    double rateLoadingByAge(const NordicHullBinderInput& in) const;
    double rateLevy(const NordicHullBinderInput& in) const;
    std::vector<std::string> validate(const NordicHullBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
