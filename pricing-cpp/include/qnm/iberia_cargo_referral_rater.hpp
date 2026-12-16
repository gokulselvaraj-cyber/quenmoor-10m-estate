// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo referral inputs as supplied by the quoting front ends.
struct IberiaCargoReferralInput {
    std::string referral_no{};
    std::string cargo_ref{};
    std::string country_code{};
    double rate_pct{};
    std::string contact_email{};
    std::string peril_code{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string port_of_discharge{};
};

/// IberiaCargoReferralRater reverses iberia cargo referral for sanction screening.
class IberiaCargoReferralRater {
public:
    explicit IberiaCargoReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoReferralInput& in) const;
    double rateDiscountForTerm(const IberiaCargoReferralInput& in) const;
    double rateDiscountByClass(const IberiaCargoReferralInput& in) const;
    double rateLevyForTerm(const IberiaCargoReferralInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoReferralInput& in) const;
    std::vector<std::string> validate(const IberiaCargoReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
