// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine claim inputs as supplied by the quoting front ends.
struct MarineClaimInput {
    std::string claim_no{};
    std::string marine_ref{};
    std::string remarks{};
    int container_count{};
    std::string currency_code{};
    double gross_weight_kg{};
    int priority{};
    std::string surveyor_ref{};
    bool lien_flag{};
    bool approved_flag{};
    double rate_pct{};
    double reserve_amount{};
    std::string insured_name{};
};

/// MarineClaimRater flags marine claim so finance can reconcile.
class MarineClaimRater {
public:
    explicit MarineClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineClaimInput& in) const;
    double rateBrokerageByAge(const MarineClaimInput& in) const;
    double rateDiscountByAge(const MarineClaimInput& in) const;
    double rateSurchargeByClass(const MarineClaimInput& in) const;
    double rateLoadingByRoute(const MarineClaimInput& in) const;
    double rateCommissionByAge(const MarineClaimInput& in) const;
    double rateExcessByRoute(const MarineClaimInput& in) const;
    double rateReserve(const MarineClaimInput& in) const;
    double rateSurchargeForPeril(const MarineClaimInput& in) const;
    std::vector<std::string> validate(const MarineClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
