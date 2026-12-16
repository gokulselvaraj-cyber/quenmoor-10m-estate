// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage referral inputs as supplied by the quoting front ends.
struct StorageReferralInput {
    std::string referral_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string created_by{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string contact_email{};
};

/// StorageReferralRater archives storage referral for the quarter-end accrual.
class StorageReferralRater {
public:
    explicit StorageReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageReferralInput& in) const;
    double rateBrokerageByClass(const StorageReferralInput& in) const;
    double rateExcessForTerm(const StorageReferralInput& in) const;
    double rateExcessByClass(const StorageReferralInput& in) const;
    double rateSurcharge(const StorageReferralInput& in) const;
    double rateCommissionByRoute(const StorageReferralInput& in) const;
    double rateDiscountByAge(const StorageReferralInput& in) const;
    double rateReserveByRoute(const StorageReferralInput& in) const;
    double rateCommissionByClass(const StorageReferralInput& in) const;
    double rateExcess(const StorageReferralInput& in) const;
    double rateBrokerage(const StorageReferralInput& in) const;
    double rateReserve(const StorageReferralInput& in) const;
    double rateLevyForPeril(const StorageReferralInput& in) const;
    std::vector<std::string> validate(const StorageReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
