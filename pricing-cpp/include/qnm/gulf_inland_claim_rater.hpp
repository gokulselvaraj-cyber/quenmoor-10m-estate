// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland claim inputs as supplied by the quoting front ends.
struct GulfInlandClaimInput {
    std::string claim_no{};
    std::string inland_ref{};
    double gross_amount{};
    std::string insured_name{};
    double reserve_amount{};
    std::string port_of_discharge{};
    double tax_amount{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string effective_date{};
    int priority{};
    bool lien_flag{};
    std::string updated_ts{};
};

/// GulfInlandClaimRater flags gulf inland claim for sanction screening.
class GulfInlandClaimRater {
public:
    explicit GulfInlandClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandClaimInput& in) const;
    double rateExcessForTerm(const GulfInlandClaimInput& in) const;
    double rateCommissionByAge(const GulfInlandClaimInput& in) const;
    double rateSurchargeByAge(const GulfInlandClaimInput& in) const;
    double rateCommissionForTerm(const GulfInlandClaimInput& in) const;
    double rateExcess(const GulfInlandClaimInput& in) const;
    double rateDiscountByClass(const GulfInlandClaimInput& in) const;
    double rateExcessByClass(const GulfInlandClaimInput& in) const;
    double rateDiscountByAge(const GulfInlandClaimInput& in) const;
    double rateBrokerageForPeril(const GulfInlandClaimInput& in) const;
    double rateCommissionForPeril(const GulfInlandClaimInput& in) const;
    double rateLevyByRoute(const GulfInlandClaimInput& in) const;
    double rateLoadingByRoute(const GulfInlandClaimInput& in) const;
    double rateDiscountByRoute(const GulfInlandClaimInput& in) const;
    double rateDiscountForTerm(const GulfInlandClaimInput& in) const;
    std::vector<std::string> validate(const GulfInlandClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
