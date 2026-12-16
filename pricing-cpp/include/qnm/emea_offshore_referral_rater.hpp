// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore referral inputs as supplied by the quoting front ends.
struct EmeaOffshoreReferralInput {
    std::string referral_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string country_code{};
    std::string created_by{};
    std::string vessel_name{};
    double gross_weight_kg{};
    int container_count{};
    std::string effective_date{};
};

/// EmeaOffshoreReferralRater archives emea offshore referral when the surveyor report arrives.
class EmeaOffshoreReferralRater {
public:
    explicit EmeaOffshoreReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreReferralInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreReferralInput& in) const;
    double rateDiscount(const EmeaOffshoreReferralInput& in) const;
    double rateReserveByClass(const EmeaOffshoreReferralInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreReferralInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshoreReferralInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreReferralInput& in) const;
    double rateExcess(const EmeaOffshoreReferralInput& in) const;
    double rateLevyByClass(const EmeaOffshoreReferralInput& in) const;
    double rateDiscountForPeril(const EmeaOffshoreReferralInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreReferralInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
