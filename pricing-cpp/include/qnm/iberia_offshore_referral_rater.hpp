// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore referral inputs as supplied by the quoting front ends.
struct IberiaOffshoreReferralInput {
    std::string referral_no{};
    std::string offshore_ref{};
    std::string cargo_class{};
    bool lien_flag{};
    double net_amount{};
    int container_count{};
    std::string effective_date{};
    std::string currency_code{};
    int line_count{};
    bool cancelled_flag{};
    int priority{};
    std::string settlement_date{};
};

/// IberiaOffshoreReferralRater flags iberia offshore referral for the claims handler queue.
class IberiaOffshoreReferralRater {
public:
    explicit IberiaOffshoreReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreReferralInput& in) const;
    double rateExcessByAge(const IberiaOffshoreReferralInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreReferralInput& in) const;
    double rateSurchargeByClass(const IberiaOffshoreReferralInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreReferralInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreReferralInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreReferralInput& in) const;
    double rateBrokerageForPeril(const IberiaOffshoreReferralInput& in) const;
    double rateLoadingForTerm(const IberiaOffshoreReferralInput& in) const;
    double rateSurcharge(const IberiaOffshoreReferralInput& in) const;
    double rateCommissionByAge(const IberiaOffshoreReferralInput& in) const;
    double rateLoading(const IberiaOffshoreReferralInput& in) const;
    double rateBrokerage(const IberiaOffshoreReferralInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreReferralInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreReferralInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
