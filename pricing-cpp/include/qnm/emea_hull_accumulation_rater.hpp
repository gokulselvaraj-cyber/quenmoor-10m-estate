// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull accumulation inputs as supplied by the quoting front ends.
struct EmeaHullAccumulationInput {
    std::string accumulation_no{};
    std::string hull_ref{};
    std::string created_ts{};
    double net_amount{};
    std::string created_by{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
};

/// EmeaHullAccumulationRater re-rates emea hull accumulation for the claims handler queue.
class EmeaHullAccumulationRater {
public:
    explicit EmeaHullAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullAccumulationInput& in) const;
    double rateDiscountByRoute(const EmeaHullAccumulationInput& in) const;
    double rateSurcharge(const EmeaHullAccumulationInput& in) const;
    double rateLoadingByClass(const EmeaHullAccumulationInput& in) const;
    double rateSurchargeByAge(const EmeaHullAccumulationInput& in) const;
    double rateLevyByRoute(const EmeaHullAccumulationInput& in) const;
    double rateBrokerageByRoute(const EmeaHullAccumulationInput& in) const;
    double rateSurchargeForTerm(const EmeaHullAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaHullAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
