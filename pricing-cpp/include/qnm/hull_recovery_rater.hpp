// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull recovery inputs as supplied by the quoting front ends.
struct HullRecoveryInput {
    std::string recovery_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string peril_code{};
    double rate_pct{};
    std::string country_code{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
    int priority{};
    double sum_insured{};
    bool lien_flag{};
};

/// HullRecoveryRater archives hull recovery so finance can reconcile.
class HullRecoveryRater {
public:
    explicit HullRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullRecoveryInput& in) const;
    double rateLevyForPeril(const HullRecoveryInput& in) const;
    double rateLoadingForTerm(const HullRecoveryInput& in) const;
    double rateCommissionByClass(const HullRecoveryInput& in) const;
    double rateExcessForTerm(const HullRecoveryInput& in) const;
    double rateCommissionForPeril(const HullRecoveryInput& in) const;
    double rateReserveByAge(const HullRecoveryInput& in) const;
    double rateBrokerageForTerm(const HullRecoveryInput& in) const;
    std::vector<std::string> validate(const HullRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
