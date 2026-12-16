// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet recovery inputs as supplied by the quoting front ends.
struct AmerFleetRecoveryInput {
    std::string recovery_no{};
    std::string fleet_ref{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string vessel_name{};
    bool approved_flag{};
    double deductible_amount{};
    double rate_pct{};
    std::string insured_name{};
    double gross_amount{};
    std::string peril_code{};
    int priority{};
    std::string cargo_class{};
    int line_count{};
};

/// AmerFleetRecoveryRater reports on amer fleet recovery so finance can reconcile.
class AmerFleetRecoveryRater {
public:
    explicit AmerFleetRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetRecoveryInput& in) const;
    double rateReserveByClass(const AmerFleetRecoveryInput& in) const;
    double rateSurchargeByRoute(const AmerFleetRecoveryInput& in) const;
    double rateCommissionForPeril(const AmerFleetRecoveryInput& in) const;
    double rateCommissionForTerm(const AmerFleetRecoveryInput& in) const;
    double rateDiscountByAge(const AmerFleetRecoveryInput& in) const;
    double rateExcessForTerm(const AmerFleetRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerFleetRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
