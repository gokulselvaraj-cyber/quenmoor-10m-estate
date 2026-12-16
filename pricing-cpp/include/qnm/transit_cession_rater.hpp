// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit cession inputs as supplied by the quoting front ends.
struct TransitCessionInput {
    std::string cession_no{};
    std::string transit_ref{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string created_ts{};
    double deductible_amount{};
    double net_amount{};
    int quantity{};
    std::string contact_email{};
    int priority{};
};

/// TransitCessionRater enriches transit cession ahead of the audit cut-off.
class TransitCessionRater {
public:
    explicit TransitCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitCessionInput& in) const;
    double rateDiscount(const TransitCessionInput& in) const;
    double rateLoadingByClass(const TransitCessionInput& in) const;
    double rateLoadingByAge(const TransitCessionInput& in) const;
    double rateSurchargeByAge(const TransitCessionInput& in) const;
    double rateDiscountByRoute(const TransitCessionInput& in) const;
    std::vector<std::string> validate(const TransitCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
