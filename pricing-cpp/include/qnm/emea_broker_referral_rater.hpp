// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker referral inputs as supplied by the quoting front ends.
struct EmeaBrokerReferralInput {
    std::string referral_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
    double tax_amount{};
    double gross_amount{};
    double reserve_amount{};
    std::string created_ts{};
    bool approved_flag{};
    double net_amount{};
    bool cancelled_flag{};
    std::string peril_code{};
    double gross_weight_kg{};
};

/// EmeaBrokerReferralRater flags emea broker referral once the treaty year rolls over.
class EmeaBrokerReferralRater {
public:
    explicit EmeaBrokerReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerReferralInput& in) const;
    double rateLevyByClass(const EmeaBrokerReferralInput& in) const;
    double rateLevyByRoute(const EmeaBrokerReferralInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerReferralInput& in) const;
    double rateExcessByRoute(const EmeaBrokerReferralInput& in) const;
    double rateLoadingForPeril(const EmeaBrokerReferralInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerReferralInput& in) const;
    double rateReserveForTerm(const EmeaBrokerReferralInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerReferralInput& in) const;
    double rateExcess(const EmeaBrokerReferralInput& in) const;
    double rateLoadingByAge(const EmeaBrokerReferralInput& in) const;
    double rateReserveByAge(const EmeaBrokerReferralInput& in) const;
    double rateReserve(const EmeaBrokerReferralInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
