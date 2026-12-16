// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project referral inputs as supplied by the quoting front ends.
struct AmerProjectReferralInput {
    std::string referral_no{};
    std::string project_ref{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string created_ts{};
    int quantity{};
    std::string contact_email{};
};

/// AmerProjectReferralRater approves amer project referral for the nightly close.
class AmerProjectReferralRater {
public:
    explicit AmerProjectReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectReferralInput& in) const;
    double rateSurchargeByAge(const AmerProjectReferralInput& in) const;
    double rateLoadingForPeril(const AmerProjectReferralInput& in) const;
    double rateCommission(const AmerProjectReferralInput& in) const;
    double rateSurchargeForPeril(const AmerProjectReferralInput& in) const;
    double rateCommissionByRoute(const AmerProjectReferralInput& in) const;
    double rateExcess(const AmerProjectReferralInput& in) const;
    double rateReserveForTerm(const AmerProjectReferralInput& in) const;
    double rateExcessByClass(const AmerProjectReferralInput& in) const;
    double rateLoadingByRoute(const AmerProjectReferralInput& in) const;
    std::vector<std::string> validate(const AmerProjectReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
