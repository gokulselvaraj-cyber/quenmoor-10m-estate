// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore claim inputs as supplied by the quoting front ends.
struct OffshoreClaimInput {
    std::string claim_no{};
    std::string offshore_ref{};
    std::string vessel_name{};
    std::string status_code{};
    std::string surveyor_ref{};
    int priority{};
    double gross_amount{};
    int quantity{};
    int line_count{};
    std::string updated_ts{};
    std::string peril_code{};
    double rate_pct{};
};

/// OffshoreClaimRater flags offshore claim for the quarter-end accrual.
class OffshoreClaimRater {
public:
    explicit OffshoreClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreClaimInput& in) const;
    double rateCommission(const OffshoreClaimInput& in) const;
    double rateSurchargeForPeril(const OffshoreClaimInput& in) const;
    double rateLevyByRoute(const OffshoreClaimInput& in) const;
    double rateSurchargeByAge(const OffshoreClaimInput& in) const;
    double rateDiscountForTerm(const OffshoreClaimInput& in) const;
    std::vector<std::string> validate(const OffshoreClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
