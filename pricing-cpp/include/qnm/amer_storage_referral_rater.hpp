// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage referral inputs as supplied by the quoting front ends.
struct AmerStorageReferralInput {
    std::string referral_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string country_code{};
    double reserve_amount{};
    double net_amount{};
    std::string vessel_name{};
    double rate_pct{};
};

/// AmerStorageReferralRater loads amer storage referral before it reaches the ledger.
class AmerStorageReferralRater {
public:
    explicit AmerStorageReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageReferralInput& in) const;
    double rateCommissionForTerm(const AmerStorageReferralInput& in) const;
    double rateReserveByRoute(const AmerStorageReferralInput& in) const;
    double rateLevyForTerm(const AmerStorageReferralInput& in) const;
    double rateSurchargeByAge(const AmerStorageReferralInput& in) const;
    std::vector<std::string> validate(const AmerStorageReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
