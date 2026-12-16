// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland referral inputs as supplied by the quoting front ends.
struct ApacInlandReferralInput {
    std::string referral_no{};
    std::string inland_ref{};
    bool approved_flag{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string cargo_class{};
    double net_amount{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string created_by{};
};

/// ApacInlandReferralRater reconciles apac inland referral so finance can reconcile.
class ApacInlandReferralRater {
public:
    explicit ApacInlandReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandReferralInput& in) const;
    double rateSurchargeByAge(const ApacInlandReferralInput& in) const;
    double rateReserve(const ApacInlandReferralInput& in) const;
    double rateLevyByAge(const ApacInlandReferralInput& in) const;
    double rateBrokerageForPeril(const ApacInlandReferralInput& in) const;
    double rateSurchargeByClass(const ApacInlandReferralInput& in) const;
    double rateBrokerageByClass(const ApacInlandReferralInput& in) const;
    double rateLoading(const ApacInlandReferralInput& in) const;
    double rateLoadingByRoute(const ApacInlandReferralInput& in) const;
    double rateCommissionForTerm(const ApacInlandReferralInput& in) const;
    std::vector<std::string> validate(const ApacInlandReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
