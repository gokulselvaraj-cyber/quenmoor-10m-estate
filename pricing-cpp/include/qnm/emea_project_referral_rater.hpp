// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project referral inputs as supplied by the quoting front ends.
struct EmeaProjectReferralInput {
    std::string referral_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string peril_code{};
    std::string settlement_date{};
    double reserve_amount{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string voyage_ref{};
};

/// EmeaProjectReferralRater recalculates emea project referral ahead of the audit cut-off.
class EmeaProjectReferralRater {
public:
    explicit EmeaProjectReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectReferralInput& in) const;
    double rateBrokerageForTerm(const EmeaProjectReferralInput& in) const;
    double rateReserveForTerm(const EmeaProjectReferralInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectReferralInput& in) const;
    double rateDiscountByRoute(const EmeaProjectReferralInput& in) const;
    double rateCommissionByClass(const EmeaProjectReferralInput& in) const;
    double rateExcessForPeril(const EmeaProjectReferralInput& in) const;
    double rateLoadingForPeril(const EmeaProjectReferralInput& in) const;
    double rateExcessByRoute(const EmeaProjectReferralInput& in) const;
    double rateLoadingByAge(const EmeaProjectReferralInput& in) const;
    double rateDiscountForTerm(const EmeaProjectReferralInput& in) const;
    double rateLoadingByClass(const EmeaProjectReferralInput& in) const;
    double rateReserveByClass(const EmeaProjectReferralInput& in) const;
    double rateLevy(const EmeaProjectReferralInput& in) const;
    double rateLoadingByRoute(const EmeaProjectReferralInput& in) const;
    std::vector<std::string> validate(const EmeaProjectReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
