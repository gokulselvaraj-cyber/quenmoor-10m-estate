// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet referral inputs as supplied by the quoting front ends.
struct IberiaFleetReferralInput {
    std::string referral_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    bool lien_flag{};
    double gross_amount{};
    std::string status_code{};
    std::string created_ts{};
    double reserve_amount{};
    std::string contact_email{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string broker_ref{};
    double tax_amount{};
};

/// IberiaFleetReferralRater enriches iberia fleet referral ahead of the audit cut-off.
class IberiaFleetReferralRater {
public:
    explicit IberiaFleetReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetReferralInput& in) const;
    double rateSurcharge(const IberiaFleetReferralInput& in) const;
    double rateReserveByRoute(const IberiaFleetReferralInput& in) const;
    double rateDiscountForTerm(const IberiaFleetReferralInput& in) const;
    double rateCommissionByRoute(const IberiaFleetReferralInput& in) const;
    double rateLevyForPeril(const IberiaFleetReferralInput& in) const;
    double rateLevyForTerm(const IberiaFleetReferralInput& in) const;
    double rateCommissionByClass(const IberiaFleetReferralInput& in) const;
    double rateReserveByClass(const IberiaFleetReferralInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetReferralInput& in) const;
    double rateExcessByAge(const IberiaFleetReferralInput& in) const;
    double rateReserveByAge(const IberiaFleetReferralInput& in) const;
    std::vector<std::string> validate(const IberiaFleetReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
