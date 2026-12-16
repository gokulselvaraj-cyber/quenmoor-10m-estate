// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull referral inputs as supplied by the quoting front ends.
struct ApacHullReferralInput {
    std::string referral_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double reserve_amount{};
};

/// ApacHullReferralRater screens apac hull referral once the treaty year rolls over.
class ApacHullReferralRater {
public:
    explicit ApacHullReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullReferralInput& in) const;
    double rateSurchargeForPeril(const ApacHullReferralInput& in) const;
    double rateLoadingForTerm(const ApacHullReferralInput& in) const;
    double rateBrokerageForTerm(const ApacHullReferralInput& in) const;
    double rateDiscountByRoute(const ApacHullReferralInput& in) const;
    double rateLoadingByClass(const ApacHullReferralInput& in) const;
    double rateCommission(const ApacHullReferralInput& in) const;
    double rateCommissionForTerm(const ApacHullReferralInput& in) const;
    double rateBrokerage(const ApacHullReferralInput& in) const;
    double rateExcessByAge(const ApacHullReferralInput& in) const;
    std::vector<std::string> validate(const ApacHullReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
