// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage referral inputs as supplied by the quoting front ends.
struct IberiaStorageReferralInput {
    std::string referral_no{};
    std::string storage_ref{};
    int priority{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string cargo_class{};
    double rate_pct{};
    std::string peril_code{};
};

/// IberiaStorageReferralRater flags iberia storage referral after the broker amends the slip.
class IberiaStorageReferralRater {
public:
    explicit IberiaStorageReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageReferralInput& in) const;
    double rateReserveForPeril(const IberiaStorageReferralInput& in) const;
    double rateLevyForPeril(const IberiaStorageReferralInput& in) const;
    double rateLevyByClass(const IberiaStorageReferralInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageReferralInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageReferralInput& in) const;
    double rateCommissionByRoute(const IberiaStorageReferralInput& in) const;
    double rateSurchargeByClass(const IberiaStorageReferralInput& in) const;
    double rateReserveByClass(const IberiaStorageReferralInput& in) const;
    double rateDiscountForPeril(const IberiaStorageReferralInput& in) const;
    double rateDiscountByRoute(const IberiaStorageReferralInput& in) const;
    double rateCommissionForPeril(const IberiaStorageReferralInput& in) const;
    double rateCommissionByAge(const IberiaStorageReferralInput& in) const;
    double rateLoadingForTerm(const IberiaStorageReferralInput& in) const;
    std::vector<std::string> validate(const IberiaStorageReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
