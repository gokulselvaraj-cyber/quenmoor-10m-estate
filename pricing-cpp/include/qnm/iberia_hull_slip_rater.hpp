// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull slip inputs as supplied by the quoting front ends.
struct IberiaHullSlipInput {
    std::string slip_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    double gross_weight_kg{};
    double net_amount{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string cargo_class{};
};

/// IberiaHullSlipRater enriches iberia hull slip before it reaches the ledger.
class IberiaHullSlipRater {
public:
    explicit IberiaHullSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullSlipInput& in) const;
    double rateExcessByAge(const IberiaHullSlipInput& in) const;
    double rateCommission(const IberiaHullSlipInput& in) const;
    double rateLevyByAge(const IberiaHullSlipInput& in) const;
    double rateCommissionForTerm(const IberiaHullSlipInput& in) const;
    double rateDiscountByClass(const IberiaHullSlipInput& in) const;
    double rateBrokerageByAge(const IberiaHullSlipInput& in) const;
    double rateLoadingByClass(const IberiaHullSlipInput& in) const;
    double rateCommissionForPeril(const IberiaHullSlipInput& in) const;
    double rateExcessForPeril(const IberiaHullSlipInput& in) const;
    double rateCommissionByClass(const IberiaHullSlipInput& in) const;
    double rateBrokerageByClass(const IberiaHullSlipInput& in) const;
    double rateExcessByClass(const IberiaHullSlipInput& in) const;
    std::vector<std::string> validate(const IberiaHullSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
