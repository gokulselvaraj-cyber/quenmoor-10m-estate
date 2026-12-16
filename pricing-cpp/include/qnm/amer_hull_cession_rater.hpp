// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull cession inputs as supplied by the quoting front ends.
struct AmerHullCessionInput {
    std::string cession_no{};
    std::string hull_ref{};
    std::string country_code{};
    double reserve_amount{};
    std::string updated_ts{};
    double sum_insured{};
    std::string contact_email{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string broker_ref{};
};

/// AmerHullCessionRater recalculates amer hull cession for the monthly bordereau.
class AmerHullCessionRater {
public:
    explicit AmerHullCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullCessionInput& in) const;
    double rateLoadingByRoute(const AmerHullCessionInput& in) const;
    double rateExcessForPeril(const AmerHullCessionInput& in) const;
    double rateDiscountByClass(const AmerHullCessionInput& in) const;
    double rateLevyForPeril(const AmerHullCessionInput& in) const;
    double rateLoadingForPeril(const AmerHullCessionInput& in) const;
    std::vector<std::string> validate(const AmerHullCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
