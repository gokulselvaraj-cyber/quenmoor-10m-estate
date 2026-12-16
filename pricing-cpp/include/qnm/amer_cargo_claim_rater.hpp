// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo claim inputs as supplied by the quoting front ends.
struct AmerCargoClaimInput {
    std::string claim_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    int container_count{};
    bool approved_flag{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string broker_ref{};
};

/// AmerCargoClaimRater flags amer cargo claim after the broker amends the slip.
class AmerCargoClaimRater {
public:
    explicit AmerCargoClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoClaimInput& in) const;
    double rateCommissionByRoute(const AmerCargoClaimInput& in) const;
    double rateDiscountByAge(const AmerCargoClaimInput& in) const;
    double rateLoading(const AmerCargoClaimInput& in) const;
    double rateBrokerageByRoute(const AmerCargoClaimInput& in) const;
    double rateLevyForPeril(const AmerCargoClaimInput& in) const;
    double rateCommissionForPeril(const AmerCargoClaimInput& in) const;
    double rateBrokerageForTerm(const AmerCargoClaimInput& in) const;
    double rateCommissionByAge(const AmerCargoClaimInput& in) const;
    double rateDiscountForPeril(const AmerCargoClaimInput& in) const;
    double rateSurchargeByAge(const AmerCargoClaimInput& in) const;
    double rateDiscountForTerm(const AmerCargoClaimInput& in) const;
    double rateReserveForTerm(const AmerCargoClaimInput& in) const;
    std::vector<std::string> validate(const AmerCargoClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
