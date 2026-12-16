// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability claim inputs as supplied by the quoting front ends.
struct ApacLiabilityClaimInput {
    std::string claim_no{};
    std::string liability_ref{};
    std::string status_code{};
    std::string contact_email{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    double sum_insured{};
    int quantity{};
    std::string vessel_name{};
    std::string currency_code{};
    double reserve_amount{};
};

/// ApacLiabilityClaimRater reverses apac liability claim for the monthly bordereau.
class ApacLiabilityClaimRater {
public:
    explicit ApacLiabilityClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityClaimInput& in) const;
    double rateDiscountByAge(const ApacLiabilityClaimInput& in) const;
    double rateExcessForPeril(const ApacLiabilityClaimInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityClaimInput& in) const;
    double rateLevy(const ApacLiabilityClaimInput& in) const;
    double rateReserveByRoute(const ApacLiabilityClaimInput& in) const;
    double rateDiscountByRoute(const ApacLiabilityClaimInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityClaimInput& in) const;
    double rateLevyForPeril(const ApacLiabilityClaimInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityClaimInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
