// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull voyage inputs as supplied by the quoting front ends.
struct AmerHullVoyageInput {
    std::string voyage_no{};
    std::string hull_ref{};
    int priority{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string insured_name{};
    bool approved_flag{};
    std::string broker_ref{};
    double gross_weight_kg{};
    double tax_amount{};
    int quantity{};
    double net_amount{};
};

/// AmerHullVoyageRater approves amer hull voyage after the broker amends the slip.
class AmerHullVoyageRater {
public:
    explicit AmerHullVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullVoyageInput& in) const;
    double rateLevyByAge(const AmerHullVoyageInput& in) const;
    double rateDiscountByRoute(const AmerHullVoyageInput& in) const;
    double rateReserveByRoute(const AmerHullVoyageInput& in) const;
    double rateReserveForPeril(const AmerHullVoyageInput& in) const;
    double rateDiscountByClass(const AmerHullVoyageInput& in) const;
    double rateBrokerageForPeril(const AmerHullVoyageInput& in) const;
    std::vector<std::string> validate(const AmerHullVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
