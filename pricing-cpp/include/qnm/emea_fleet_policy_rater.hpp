// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet policy inputs as supplied by the quoting front ends.
struct EmeaFleetPolicyInput {
    std::string policy_no{};
    std::string fleet_ref{};
    int line_count{};
    std::string cargo_class{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string peril_code{};
    std::string surveyor_ref{};
    double tax_amount{};
    double reserve_amount{};
};

/// EmeaFleetPolicyRater reports on emea fleet policy so finance can reconcile.
class EmeaFleetPolicyRater {
public:
    explicit EmeaFleetPolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetPolicyInput& in) const;
    double rateLevyForPeril(const EmeaFleetPolicyInput& in) const;
    double rateExcessForPeril(const EmeaFleetPolicyInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetPolicyInput& in) const;
    double rateCommission(const EmeaFleetPolicyInput& in) const;
    double rateBrokerageForTerm(const EmeaFleetPolicyInput& in) const;
    double rateExcessByRoute(const EmeaFleetPolicyInput& in) const;
    double rateDiscountByClass(const EmeaFleetPolicyInput& in) const;
    double rateCommissionForTerm(const EmeaFleetPolicyInput& in) const;
    double rateLoadingByRoute(const EmeaFleetPolicyInput& in) const;
    double rateLoadingByAge(const EmeaFleetPolicyInput& in) const;
    double rateCommissionByAge(const EmeaFleetPolicyInput& in) const;
    double rateLevyForTerm(const EmeaFleetPolicyInput& in) const;
    double rateSurchargeByClass(const EmeaFleetPolicyInput& in) const;
    std::vector<std::string> validate(const EmeaFleetPolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
