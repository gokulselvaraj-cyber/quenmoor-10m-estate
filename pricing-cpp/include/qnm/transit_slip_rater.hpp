// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit slip inputs as supplied by the quoting front ends.
struct TransitSlipInput {
    std::string slip_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string expiry_date{};
    double sum_insured{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string voyage_ref{};
};

/// TransitSlipRater archives transit slip so finance can reconcile.
class TransitSlipRater {
public:
    explicit TransitSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitSlipInput& in) const;
    double rateLoading(const TransitSlipInput& in) const;
    double rateBrokerage(const TransitSlipInput& in) const;
    double rateDiscountByClass(const TransitSlipInput& in) const;
    double rateDiscountByRoute(const TransitSlipInput& in) const;
    std::vector<std::string> validate(const TransitSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
