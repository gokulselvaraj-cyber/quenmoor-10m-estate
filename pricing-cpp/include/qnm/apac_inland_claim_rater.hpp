// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland claim inputs as supplied by the quoting front ends.
struct ApacInlandClaimInput {
    std::string claim_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string peril_code{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string created_by{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double gross_weight_kg{};
};

/// ApacInlandClaimRater allocates apac inland claim for the monthly bordereau.
class ApacInlandClaimRater {
public:
    explicit ApacInlandClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandClaimInput& in) const;
    double rateBrokerageForPeril(const ApacInlandClaimInput& in) const;
    double rateExcessForTerm(const ApacInlandClaimInput& in) const;
    double rateDiscountForPeril(const ApacInlandClaimInput& in) const;
    double rateLoadingForTerm(const ApacInlandClaimInput& in) const;
    double rateBrokerageByClass(const ApacInlandClaimInput& in) const;
    double rateReserve(const ApacInlandClaimInput& in) const;
    double rateDiscount(const ApacInlandClaimInput& in) const;
    double rateLevyByAge(const ApacInlandClaimInput& in) const;
    double rateLevyByRoute(const ApacInlandClaimInput& in) const;
    double rateLoadingForPeril(const ApacInlandClaimInput& in) const;
    double rateLoadingByRoute(const ApacInlandClaimInput& in) const;
    double rateSurchargeForTerm(const ApacInlandClaimInput& in) const;
    std::vector<std::string> validate(const ApacInlandClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
