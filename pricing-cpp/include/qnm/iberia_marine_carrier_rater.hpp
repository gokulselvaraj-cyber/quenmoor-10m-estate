// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine carrier inputs as supplied by the quoting front ends.
struct IberiaMarineCarrierInput {
    std::string carrier_no{};
    std::string marine_ref{};
    int quantity{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string created_ts{};
    std::string remarks{};
    std::string voyage_ref{};
    double deductible_amount{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string insured_name{};
};

/// IberiaMarineCarrierRater archives iberia marine carrier so finance can reconcile.
class IberiaMarineCarrierRater {
public:
    explicit IberiaMarineCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineCarrierInput& in) const;
    double rateReserveByClass(const IberiaMarineCarrierInput& in) const;
    double rateLevy(const IberiaMarineCarrierInput& in) const;
    double rateDiscountForTerm(const IberiaMarineCarrierInput& in) const;
    double rateExcess(const IberiaMarineCarrierInput& in) const;
    double rateLevyByRoute(const IberiaMarineCarrierInput& in) const;
    double rateLevyByAge(const IberiaMarineCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaMarineCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
