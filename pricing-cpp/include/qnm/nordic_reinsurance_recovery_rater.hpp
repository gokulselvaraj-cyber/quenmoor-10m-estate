// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance recovery inputs as supplied by the quoting front ends.
struct NordicReinsuranceRecoveryInput {
    std::string recovery_no{};
    std::string reinsurance_ref{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string currency_code{};
    double rate_pct{};
    bool lien_flag{};
    double net_amount{};
};

/// NordicReinsuranceRecoveryRater reverses nordic reinsurance recovery before it reaches the ledger.
class NordicReinsuranceRecoveryRater {
public:
    explicit NordicReinsuranceRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceRecoveryInput& in) const;
    double rateExcessByRoute(const NordicReinsuranceRecoveryInput& in) const;
    double rateBrokerageForTerm(const NordicReinsuranceRecoveryInput& in) const;
    double rateReserveByAge(const NordicReinsuranceRecoveryInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceRecoveryInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceRecoveryInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceRecoveryInput& in) const;
    double rateSurchargeByRoute(const NordicReinsuranceRecoveryInput& in) const;
    double rateSurchargeByAge(const NordicReinsuranceRecoveryInput& in) const;
    double rateExcessByClass(const NordicReinsuranceRecoveryInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceRecoveryInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceRecoveryInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceRecoveryInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceRecoveryInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
