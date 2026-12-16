// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo referral inputs as supplied by the quoting front ends.
struct ApacCargoReferralInput {
    std::string referral_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string settlement_date{};
    std::string created_by{};
    std::string contact_email{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double reserve_amount{};
    double net_amount{};
};

/// ApacCargoReferralRater re-rates apac cargo referral ahead of the audit cut-off.
class ApacCargoReferralRater {
public:
    explicit ApacCargoReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoReferralInput& in) const;
    double rateDiscountForPeril(const ApacCargoReferralInput& in) const;
    double rateReserveByClass(const ApacCargoReferralInput& in) const;
    double rateSurchargeByRoute(const ApacCargoReferralInput& in) const;
    double rateLevy(const ApacCargoReferralInput& in) const;
    double rateCommissionForTerm(const ApacCargoReferralInput& in) const;
    double rateSurchargeForPeril(const ApacCargoReferralInput& in) const;
    double rateCommissionByAge(const ApacCargoReferralInput& in) const;
    double rateDiscountByClass(const ApacCargoReferralInput& in) const;
    double rateLoadingByClass(const ApacCargoReferralInput& in) const;
    double rateCommission(const ApacCargoReferralInput& in) const;
    double rateLevyForPeril(const ApacCargoReferralInput& in) const;
    double rateDiscountForTerm(const ApacCargoReferralInput& in) const;
    double rateCommissionByRoute(const ApacCargoReferralInput& in) const;
    std::vector<std::string> validate(const ApacCargoReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
