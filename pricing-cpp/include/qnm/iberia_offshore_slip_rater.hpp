// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore slip inputs as supplied by the quoting front ends.
struct IberiaOffshoreSlipInput {
    std::string slip_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string cargo_class{};
    double tax_amount{};
    std::string voyage_ref{};
    double net_amount{};
    std::string port_of_loading{};
};

/// IberiaOffshoreSlipRater reconciles iberia offshore slip ahead of the audit cut-off.
class IberiaOffshoreSlipRater {
public:
    explicit IberiaOffshoreSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreSlipInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreSlipInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreSlipInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreSlipInput& in) const;
    double rateSurcharge(const IberiaOffshoreSlipInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
