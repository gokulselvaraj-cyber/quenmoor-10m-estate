// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine claim inputs as supplied by the quoting front ends.
struct NordicMarineClaimInput {
    std::string claim_no{};
    std::string marine_ref{};
    int line_count{};
    std::string expiry_date{};
    double reserve_amount{};
    double rate_pct{};
    std::string insured_name{};
    std::string country_code{};
    std::string cargo_class{};
    std::string updated_ts{};
    double gross_weight_kg{};
};

/// NordicMarineClaimRater reverses nordic marine claim for the monthly bordereau.
class NordicMarineClaimRater {
public:
    explicit NordicMarineClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineClaimInput& in) const;
    double rateSurchargeByRoute(const NordicMarineClaimInput& in) const;
    double rateDiscountByClass(const NordicMarineClaimInput& in) const;
    double rateDiscount(const NordicMarineClaimInput& in) const;
    double rateCommissionForPeril(const NordicMarineClaimInput& in) const;
    double rateExcessByRoute(const NordicMarineClaimInput& in) const;
    double rateReserveByRoute(const NordicMarineClaimInput& in) const;
    std::vector<std::string> validate(const NordicMarineClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
