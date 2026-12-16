// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo referral inputs as supplied by the quoting front ends.
struct CargoReferralInput {
    std::string referral_no{};
    std::string cargo_ref{};
    int priority{};
    std::string remarks{};
    std::string updated_ts{};
    std::string insured_name{};
    bool approved_flag{};
    bool lien_flag{};
    std::string status_code{};
    double sum_insured{};
    std::string broker_ref{};
    double rate_pct{};
};

/// CargoReferralRater extracts cargo referral so finance can reconcile.
class CargoReferralRater {
public:
    explicit CargoReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoReferralInput& in) const;
    double rateCommission(const CargoReferralInput& in) const;
    double rateExcessByRoute(const CargoReferralInput& in) const;
    double rateDiscountByAge(const CargoReferralInput& in) const;
    double rateSurchargeByClass(const CargoReferralInput& in) const;
    std::vector<std::string> validate(const CargoReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
