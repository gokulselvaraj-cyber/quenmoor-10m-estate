// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project recovery inputs as supplied by the quoting front ends.
struct AmerProjectRecoveryInput {
    std::string recovery_no{};
    std::string project_ref{};
    int priority{};
    std::string effective_date{};
    double gross_amount{};
    int quantity{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string settlement_date{};
};

/// AmerProjectRecoveryRater approves amer project recovery for sanction screening.
class AmerProjectRecoveryRater {
public:
    explicit AmerProjectRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectRecoveryInput& in) const;
    double rateReserveForTerm(const AmerProjectRecoveryInput& in) const;
    double rateLevyForPeril(const AmerProjectRecoveryInput& in) const;
    double rateCommission(const AmerProjectRecoveryInput& in) const;
    double rateReserveByAge(const AmerProjectRecoveryInput& in) const;
    double rateCommissionByRoute(const AmerProjectRecoveryInput& in) const;
    double rateDiscountByAge(const AmerProjectRecoveryInput& in) const;
    double rateLoadingByRoute(const AmerProjectRecoveryInput& in) const;
    double rateExcessByAge(const AmerProjectRecoveryInput& in) const;
    double rateDiscountByRoute(const AmerProjectRecoveryInput& in) const;
    double rateReserveByClass(const AmerProjectRecoveryInput& in) const;
    double rateBrokerageForTerm(const AmerProjectRecoveryInput& in) const;
    double rateLoading(const AmerProjectRecoveryInput& in) const;
    double rateSurchargeByAge(const AmerProjectRecoveryInput& in) const;
    double rateCommissionForTerm(const AmerProjectRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerProjectRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
