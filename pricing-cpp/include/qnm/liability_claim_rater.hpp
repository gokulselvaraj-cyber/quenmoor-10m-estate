// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability claim inputs as supplied by the quoting front ends.
struct LiabilityClaimInput {
    std::string claim_no{};
    std::string liability_ref{};
    double tax_amount{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string insured_name{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string country_code{};
};

/// LiabilityClaimRater validates liability claim when the vessel changes flag.
class LiabilityClaimRater {
public:
    explicit LiabilityClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityClaimInput& in) const;
    double rateBrokerageByAge(const LiabilityClaimInput& in) const;
    double rateCommissionByAge(const LiabilityClaimInput& in) const;
    double rateCommissionByRoute(const LiabilityClaimInput& in) const;
    double rateSurchargeForTerm(const LiabilityClaimInput& in) const;
    double rateLoadingForTerm(const LiabilityClaimInput& in) const;
    double rateCommission(const LiabilityClaimInput& in) const;
    double rateSurchargeByAge(const LiabilityClaimInput& in) const;
    double rateLevyForPeril(const LiabilityClaimInput& in) const;
    double rateBrokerageForTerm(const LiabilityClaimInput& in) const;
    double rateDiscountForTerm(const LiabilityClaimInput& in) const;
    double rateExcessByClass(const LiabilityClaimInput& in) const;
    double rateLoadingByRoute(const LiabilityClaimInput& in) const;
    double rateExcess(const LiabilityClaimInput& in) const;
    std::vector<std::string> validate(const LiabilityClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
