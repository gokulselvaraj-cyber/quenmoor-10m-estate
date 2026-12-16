// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage referral inputs as supplied by the quoting front ends.
struct NordicStorageReferralInput {
    std::string referral_no{};
    std::string storage_ref{};
    std::string created_ts{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string created_by{};
    double net_amount{};
    std::string status_code{};
    std::string contact_email{};
    std::string settlement_date{};
};

/// NordicStorageReferralRater approves nordic storage referral for sanction screening.
class NordicStorageReferralRater {
public:
    explicit NordicStorageReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageReferralInput& in) const;
    double rateDiscountByAge(const NordicStorageReferralInput& in) const;
    double rateCommissionForTerm(const NordicStorageReferralInput& in) const;
    double rateExcessByAge(const NordicStorageReferralInput& in) const;
    double rateLevyForPeril(const NordicStorageReferralInput& in) const;
    double rateLevyByRoute(const NordicStorageReferralInput& in) const;
    double rateLoadingByRoute(const NordicStorageReferralInput& in) const;
    double rateCommission(const NordicStorageReferralInput& in) const;
    std::vector<std::string> validate(const NordicStorageReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
