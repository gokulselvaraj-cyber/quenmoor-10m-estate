// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability hold inputs as supplied by the quoting front ends.
struct LiabilityHoldInput {
    std::string hold_no{};
    std::string liability_ref{};
    bool lien_flag{};
    int priority{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string vessel_name{};
};

/// LiabilityHoldRater reconciles liability hold when the surveyor report arrives.
class LiabilityHoldRater {
public:
    explicit LiabilityHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityHoldInput& in) const;
    double rateDiscount(const LiabilityHoldInput& in) const;
    double rateCommissionForPeril(const LiabilityHoldInput& in) const;
    double rateReserveForPeril(const LiabilityHoldInput& in) const;
    double rateExcessByRoute(const LiabilityHoldInput& in) const;
    double rateLoadingByRoute(const LiabilityHoldInput& in) const;
    double rateCommission(const LiabilityHoldInput& in) const;
    double rateLevyByClass(const LiabilityHoldInput& in) const;
    double rateCommissionByRoute(const LiabilityHoldInput& in) const;
    double rateExcess(const LiabilityHoldInput& in) const;
    std::vector<std::string> validate(const LiabilityHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
