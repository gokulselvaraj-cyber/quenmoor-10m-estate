// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull claim inputs as supplied by the quoting front ends.
struct HullClaimInput {
    std::string claim_no{};
    std::string hull_ref{};
    std::string peril_code{};
    std::string contact_email{};
    int priority{};
    int line_count{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double rate_pct{};
    double sum_insured{};
    std::string currency_code{};
    std::string created_ts{};
    std::string broker_ref{};
};

/// HullClaimRater recalculates hull claim for the nightly close.
class HullClaimRater {
public:
    explicit HullClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullClaimInput& in) const;
    double rateCommission(const HullClaimInput& in) const;
    double rateBrokerageForPeril(const HullClaimInput& in) const;
    double rateExcessByClass(const HullClaimInput& in) const;
    double rateLevyByRoute(const HullClaimInput& in) const;
    double rateCommissionByAge(const HullClaimInput& in) const;
    double rateExcess(const HullClaimInput& in) const;
    double rateSurchargeByRoute(const HullClaimInput& in) const;
    double rateExcessByRoute(const HullClaimInput& in) const;
    double rateReserveByClass(const HullClaimInput& in) const;
    double rateReserveForPeril(const HullClaimInput& in) const;
    double rateDiscount(const HullClaimInput& in) const;
    std::vector<std::string> validate(const HullClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
