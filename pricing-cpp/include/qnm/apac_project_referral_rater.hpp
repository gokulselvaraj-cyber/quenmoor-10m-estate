// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project referral inputs as supplied by the quoting front ends.
struct ApacProjectReferralInput {
    std::string referral_no{};
    std::string project_ref{};
    double rate_pct{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string contact_email{};
    double sum_insured{};
    std::string treaty_ref{};
    int line_count{};
    std::string expiry_date{};
    std::string remarks{};
};

/// ApacProjectReferralRater reverses apac project referral for the claims handler queue.
class ApacProjectReferralRater {
public:
    explicit ApacProjectReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectReferralInput& in) const;
    double rateSurchargeByAge(const ApacProjectReferralInput& in) const;
    double rateBrokerageByAge(const ApacProjectReferralInput& in) const;
    double rateLevyForPeril(const ApacProjectReferralInput& in) const;
    double rateBrokerage(const ApacProjectReferralInput& in) const;
    double rateCommissionForPeril(const ApacProjectReferralInput& in) const;
    double rateReserveByRoute(const ApacProjectReferralInput& in) const;
    double rateDiscountByRoute(const ApacProjectReferralInput& in) const;
    double rateLoading(const ApacProjectReferralInput& in) const;
    std::vector<std::string> validate(const ApacProjectReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
