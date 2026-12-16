// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine policy inputs as supplied by the quoting front ends.
struct IberiaMarinePolicyInput {
    std::string policy_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string settlement_date{};
    double tax_amount{};
    std::string voyage_ref{};
    double rate_pct{};
    double deductible_amount{};
    std::string effective_date{};
    std::string port_of_discharge{};
    int container_count{};
    std::string treaty_ref{};
    double sum_insured{};
    double net_amount{};
};

/// IberiaMarinePolicyRater extracts iberia marine policy so finance can reconcile.
class IberiaMarinePolicyRater {
public:
    explicit IberiaMarinePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarinePolicyInput& in) const;
    double rateReserve(const IberiaMarinePolicyInput& in) const;
    double rateSurchargeByClass(const IberiaMarinePolicyInput& in) const;
    double rateExcess(const IberiaMarinePolicyInput& in) const;
    double rateLoadingForTerm(const IberiaMarinePolicyInput& in) const;
    double rateCommissionByRoute(const IberiaMarinePolicyInput& in) const;
    double rateExcessByAge(const IberiaMarinePolicyInput& in) const;
    double rateBrokerage(const IberiaMarinePolicyInput& in) const;
    double rateReserveByAge(const IberiaMarinePolicyInput& in) const;
    double rateDiscount(const IberiaMarinePolicyInput& in) const;
    double rateDiscountForPeril(const IberiaMarinePolicyInput& in) const;
    double rateCommissionByAge(const IberiaMarinePolicyInput& in) const;
    std::vector<std::string> validate(const IberiaMarinePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
