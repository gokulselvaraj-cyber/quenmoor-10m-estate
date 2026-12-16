// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo exclusion inputs as supplied by the quoting front ends.
struct NordicCargoExclusionInput {
    std::string exclusion_no{};
    std::string cargo_ref{};
    int priority{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string effective_date{};
    double tax_amount{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string insured_name{};
};

/// NordicCargoExclusionRater allocates nordic cargo exclusion when the surveyor report arrives.
class NordicCargoExclusionRater {
public:
    explicit NordicCargoExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoExclusionInput& in) const;
    double rateDiscount(const NordicCargoExclusionInput& in) const;
    double rateCommissionForTerm(const NordicCargoExclusionInput& in) const;
    double rateBrokerageByRoute(const NordicCargoExclusionInput& in) const;
    double rateSurchargeForPeril(const NordicCargoExclusionInput& in) const;
    double rateReserveByAge(const NordicCargoExclusionInput& in) const;
    double rateSurchargeByRoute(const NordicCargoExclusionInput& in) const;
    double rateExcessByClass(const NordicCargoExclusionInput& in) const;
    double rateExcessByAge(const NordicCargoExclusionInput& in) const;
    double rateLoadingForPeril(const NordicCargoExclusionInput& in) const;
    double rateBrokerageByClass(const NordicCargoExclusionInput& in) const;
    double rateSurchargeForTerm(const NordicCargoExclusionInput& in) const;
    std::vector<std::string> validate(const NordicCargoExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
