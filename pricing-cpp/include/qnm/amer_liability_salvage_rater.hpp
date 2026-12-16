// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability salvage inputs as supplied by the quoting front ends.
struct AmerLiabilitySalvageInput {
    std::string salvage_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    std::string created_by{};
    double net_amount{};
    int quantity{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string peril_code{};
    double rate_pct{};
    double gross_weight_kg{};
    int priority{};
    std::string remarks{};
    double reserve_amount{};
};

/// AmerLiabilitySalvageRater loads amer liability salvage for the quarter-end accrual.
class AmerLiabilitySalvageRater {
public:
    explicit AmerLiabilitySalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilitySalvageInput& in) const;
    double rateCommissionByRoute(const AmerLiabilitySalvageInput& in) const;
    double rateLoadingByRoute(const AmerLiabilitySalvageInput& in) const;
    double rateLevy(const AmerLiabilitySalvageInput& in) const;
    double rateDiscountForPeril(const AmerLiabilitySalvageInput& in) const;
    double rateExcessForPeril(const AmerLiabilitySalvageInput& in) const;
    double rateExcess(const AmerLiabilitySalvageInput& in) const;
    double rateReserveByClass(const AmerLiabilitySalvageInput& in) const;
    double rateDiscountForTerm(const AmerLiabilitySalvageInput& in) const;
    std::vector<std::string> validate(const AmerLiabilitySalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
