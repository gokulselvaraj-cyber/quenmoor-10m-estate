// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine reconciliation inputs as supplied by the quoting front ends.
struct NordicMarineReconciliationInput {
    std::string reconciliation_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string currency_code{};
};

/// NordicMarineReconciliationRater flags nordic marine reconciliation before it reaches the ledger.
class NordicMarineReconciliationRater {
public:
    explicit NordicMarineReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineReconciliationInput& in) const;
    double rateCommissionByAge(const NordicMarineReconciliationInput& in) const;
    double rateExcessByClass(const NordicMarineReconciliationInput& in) const;
    double rateSurchargeByAge(const NordicMarineReconciliationInput& in) const;
    double rateBrokerageForPeril(const NordicMarineReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicMarineReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
