// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability exclusion inputs as supplied by the quoting front ends.
struct AmerLiabilityExclusionInput {
    std::string exclusion_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string vessel_name{};
    double rate_pct{};
    int quantity{};
    std::string updated_ts{};
    std::string contact_email{};
    std::string peril_code{};
    std::string status_code{};
    std::string country_code{};
    double net_amount{};
};

/// AmerLiabilityExclusionRater approves amer liability exclusion for the quarter-end accrual.
class AmerLiabilityExclusionRater {
public:
    explicit AmerLiabilityExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityExclusionInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityExclusionInput& in) const;
    double rateLevyByRoute(const AmerLiabilityExclusionInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityExclusionInput& in) const;
    double rateReserveByAge(const AmerLiabilityExclusionInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityExclusionInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
