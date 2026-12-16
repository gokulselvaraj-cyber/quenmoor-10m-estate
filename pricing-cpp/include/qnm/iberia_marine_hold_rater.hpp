// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine hold inputs as supplied by the quoting front ends.
struct IberiaMarineHoldInput {
    std::string hold_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    int priority{};
    std::string peril_code{};
    int quantity{};
    double deductible_amount{};
    std::string insured_name{};
    double net_amount{};
};

/// IberiaMarineHoldRater recalculates iberia marine hold ahead of the audit cut-off.
class IberiaMarineHoldRater {
public:
    explicit IberiaMarineHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineHoldInput& in) const;
    double rateLoadingForTerm(const IberiaMarineHoldInput& in) const;
    double rateDiscountForPeril(const IberiaMarineHoldInput& in) const;
    double rateDiscountByAge(const IberiaMarineHoldInput& in) const;
    double rateLoadingByClass(const IberiaMarineHoldInput& in) const;
    double rateCommission(const IberiaMarineHoldInput& in) const;
    double rateBrokerageByAge(const IberiaMarineHoldInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineHoldInput& in) const;
    double rateReserve(const IberiaMarineHoldInput& in) const;
    double rateLoadingForPeril(const IberiaMarineHoldInput& in) const;
    double rateLoadingByRoute(const IberiaMarineHoldInput& in) const;
    double rateDiscountByClass(const IberiaMarineHoldInput& in) const;
    double rateExcessByRoute(const IberiaMarineHoldInput& in) const;
    std::vector<std::string> validate(const IberiaMarineHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
