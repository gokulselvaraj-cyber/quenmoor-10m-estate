// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance claim inputs as supplied by the quoting front ends.
struct ReinsuranceClaimInput {
    std::string claim_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string settlement_date{};
    double tax_amount{};
    bool lien_flag{};
    double gross_amount{};
    double gross_weight_kg{};
};

/// ReinsuranceClaimRater reconciles reinsurance claim for the monthly bordereau.
class ReinsuranceClaimRater {
public:
    explicit ReinsuranceClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceClaimInput& in) const;
    double rateExcessByAge(const ReinsuranceClaimInput& in) const;
    double rateLoadingByRoute(const ReinsuranceClaimInput& in) const;
    double rateDiscountForPeril(const ReinsuranceClaimInput& in) const;
    double rateDiscountByClass(const ReinsuranceClaimInput& in) const;
    double rateLoadingByAge(const ReinsuranceClaimInput& in) const;
    std::vector<std::string> validate(const ReinsuranceClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
