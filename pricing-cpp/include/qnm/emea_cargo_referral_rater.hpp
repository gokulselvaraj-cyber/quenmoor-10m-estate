// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo referral inputs as supplied by the quoting front ends.
struct EmeaCargoReferralInput {
    std::string referral_no{};
    std::string cargo_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string currency_code{};
    double tax_amount{};
};

/// EmeaCargoReferralRater reverses emea cargo referral when the vessel changes flag.
class EmeaCargoReferralRater {
public:
    explicit EmeaCargoReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoReferralInput& in) const;
    double rateExcessByRoute(const EmeaCargoReferralInput& in) const;
    double rateLoadingForPeril(const EmeaCargoReferralInput& in) const;
    double rateSurchargeByClass(const EmeaCargoReferralInput& in) const;
    double rateLevy(const EmeaCargoReferralInput& in) const;
    double rateDiscountByRoute(const EmeaCargoReferralInput& in) const;
    std::vector<std::string> validate(const EmeaCargoReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
