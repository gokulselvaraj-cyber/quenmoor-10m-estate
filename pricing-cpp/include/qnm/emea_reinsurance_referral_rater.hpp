// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance referral inputs as supplied by the quoting front ends.
struct EmeaReinsuranceReferralInput {
    std::string referral_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string cargo_class{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string status_code{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string created_by{};
    std::string voyage_ref{};
};

/// EmeaReinsuranceReferralRater loads emea reinsurance referral when the vessel changes flag.
class EmeaReinsuranceReferralRater {
public:
    explicit EmeaReinsuranceReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceReferralInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceReferralInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceReferralInput& in) const;
    double rateReserveByClass(const EmeaReinsuranceReferralInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceReferralInput& in) const;
    double rateExcessForPeril(const EmeaReinsuranceReferralInput& in) const;
    double rateLevyByAge(const EmeaReinsuranceReferralInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceReferralInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
