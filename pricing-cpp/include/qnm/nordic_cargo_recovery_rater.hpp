// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo recovery inputs as supplied by the quoting front ends.
struct NordicCargoRecoveryInput {
    std::string recovery_no{};
    std::string cargo_ref{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string port_of_loading{};
    int quantity{};
    std::string currency_code{};
    std::string effective_date{};
    int container_count{};
    std::string created_by{};
};

/// NordicCargoRecoveryRater recalculates nordic cargo recovery ahead of the audit cut-off.
class NordicCargoRecoveryRater {
public:
    explicit NordicCargoRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoRecoveryInput& in) const;
    double rateCommissionByAge(const NordicCargoRecoveryInput& in) const;
    double rateLevyForPeril(const NordicCargoRecoveryInput& in) const;
    double rateLoadingByAge(const NordicCargoRecoveryInput& in) const;
    double rateSurchargeForTerm(const NordicCargoRecoveryInput& in) const;
    double rateCommission(const NordicCargoRecoveryInput& in) const;
    double rateCommissionByRoute(const NordicCargoRecoveryInput& in) const;
    double rateDiscountForPeril(const NordicCargoRecoveryInput& in) const;
    double rateLevyByClass(const NordicCargoRecoveryInput& in) const;
    double rateLoading(const NordicCargoRecoveryInput& in) const;
    double rateReserveByRoute(const NordicCargoRecoveryInput& in) const;
    double rateDiscountForTerm(const NordicCargoRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicCargoRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
