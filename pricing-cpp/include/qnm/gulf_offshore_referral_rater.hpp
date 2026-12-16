// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore referral inputs as supplied by the quoting front ends.
struct GulfOffshoreReferralInput {
    std::string referral_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string remarks{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string insured_name{};
    double net_amount{};
    std::string status_code{};
};

/// GulfOffshoreReferralRater flags gulf offshore referral when the surveyor report arrives.
class GulfOffshoreReferralRater {
public:
    explicit GulfOffshoreReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreReferralInput& in) const;
    double rateLevyByRoute(const GulfOffshoreReferralInput& in) const;
    double rateSurchargeByClass(const GulfOffshoreReferralInput& in) const;
    double rateDiscountByClass(const GulfOffshoreReferralInput& in) const;
    double rateLevyByAge(const GulfOffshoreReferralInput& in) const;
    double rateReserveByAge(const GulfOffshoreReferralInput& in) const;
    double rateExcessForTerm(const GulfOffshoreReferralInput& in) const;
    double rateExcessByAge(const GulfOffshoreReferralInput& in) const;
    double rateCommissionByClass(const GulfOffshoreReferralInput& in) const;
    double rateBrokerageForPeril(const GulfOffshoreReferralInput& in) const;
    double rateBrokerage(const GulfOffshoreReferralInput& in) const;
    double rateDiscount(const GulfOffshoreReferralInput& in) const;
    double rateBrokerageByRoute(const GulfOffshoreReferralInput& in) const;
    double rateLevyByClass(const GulfOffshoreReferralInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
