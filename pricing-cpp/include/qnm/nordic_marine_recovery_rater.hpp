// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine recovery inputs as supplied by the quoting front ends.
struct NordicMarineRecoveryInput {
    std::string recovery_no{};
    std::string marine_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string currency_code{};
    int priority{};
};

/// NordicMarineRecoveryRater approves nordic marine recovery so finance can reconcile.
class NordicMarineRecoveryRater {
public:
    explicit NordicMarineRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineRecoveryInput& in) const;
    double rateExcessForPeril(const NordicMarineRecoveryInput& in) const;
    double rateSurchargeForPeril(const NordicMarineRecoveryInput& in) const;
    double rateReserveByRoute(const NordicMarineRecoveryInput& in) const;
    double rateExcess(const NordicMarineRecoveryInput& in) const;
    double rateExcessByAge(const NordicMarineRecoveryInput& in) const;
    double rateLevyByClass(const NordicMarineRecoveryInput& in) const;
    double rateBrokerageByAge(const NordicMarineRecoveryInput& in) const;
    double rateCommissionByRoute(const NordicMarineRecoveryInput& in) const;
    double rateSurchargeByClass(const NordicMarineRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicMarineRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
