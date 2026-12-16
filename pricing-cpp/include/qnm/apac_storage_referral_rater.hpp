// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage referral inputs as supplied by the quoting front ends.
struct ApacStorageReferralInput {
    std::string referral_no{};
    std::string storage_ref{};
    std::string peril_code{};
    double tax_amount{};
    int quantity{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string status_code{};
    std::string broker_ref{};
    std::string vessel_name{};
    double net_amount{};
    int priority{};
};

/// ApacStorageReferralRater posts apac storage referral so finance can reconcile.
class ApacStorageReferralRater {
public:
    explicit ApacStorageReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageReferralInput& in) const;
    double rateDiscountForPeril(const ApacStorageReferralInput& in) const;
    double rateReserve(const ApacStorageReferralInput& in) const;
    double rateReserveByClass(const ApacStorageReferralInput& in) const;
    double rateLoadingByClass(const ApacStorageReferralInput& in) const;
    double rateLevyByAge(const ApacStorageReferralInput& in) const;
    double rateCommissionByClass(const ApacStorageReferralInput& in) const;
    double rateBrokerage(const ApacStorageReferralInput& in) const;
    double rateSurchargeForPeril(const ApacStorageReferralInput& in) const;
    double rateBrokerageByRoute(const ApacStorageReferralInput& in) const;
    std::vector<std::string> validate(const ApacStorageReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
