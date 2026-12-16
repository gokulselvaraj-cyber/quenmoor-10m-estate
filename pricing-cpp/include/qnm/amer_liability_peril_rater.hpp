// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability peril inputs as supplied by the quoting front ends.
struct AmerLiabilityPerilInput {
    std::string peril_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string voyage_ref{};
    int quantity{};
    std::string created_ts{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string peril_code{};
};

/// AmerLiabilityPerilRater reverses amer liability peril ahead of the audit cut-off.
class AmerLiabilityPerilRater {
public:
    explicit AmerLiabilityPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityPerilInput& in) const;
    double rateLevy(const AmerLiabilityPerilInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityPerilInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityPerilInput& in) const;
    double rateCommission(const AmerLiabilityPerilInput& in) const;
    double rateExcess(const AmerLiabilityPerilInput& in) const;
    double rateSurchargeByRoute(const AmerLiabilityPerilInput& in) const;
    double rateCommissionForTerm(const AmerLiabilityPerilInput& in) const;
    double rateExcessByRoute(const AmerLiabilityPerilInput& in) const;
    double rateSurcharge(const AmerLiabilityPerilInput& in) const;
    double rateCommissionForPeril(const AmerLiabilityPerilInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityPerilInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
