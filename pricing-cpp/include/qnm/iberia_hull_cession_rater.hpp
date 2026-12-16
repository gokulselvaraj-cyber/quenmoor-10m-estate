// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull cession inputs as supplied by the quoting front ends.
struct IberiaHullCessionInput {
    std::string cession_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string created_ts{};
    double deductible_amount{};
    std::string cargo_class{};
    int container_count{};
};

/// IberiaHullCessionRater reconciles iberia hull cession for the nightly close.
class IberiaHullCessionRater {
public:
    explicit IberiaHullCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullCessionInput& in) const;
    double rateExcessForPeril(const IberiaHullCessionInput& in) const;
    double rateDiscountByRoute(const IberiaHullCessionInput& in) const;
    double rateLevyForPeril(const IberiaHullCessionInput& in) const;
    double rateLevyForTerm(const IberiaHullCessionInput& in) const;
    double rateReserveByAge(const IberiaHullCessionInput& in) const;
    double rateCommissionByClass(const IberiaHullCessionInput& in) const;
    std::vector<std::string> validate(const IberiaHullCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
