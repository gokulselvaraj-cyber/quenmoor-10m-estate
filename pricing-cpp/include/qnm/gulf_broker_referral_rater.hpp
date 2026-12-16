// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker referral inputs as supplied by the quoting front ends.
struct GulfBrokerReferralInput {
    std::string referral_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string settlement_date{};
    double net_amount{};
    std::string voyage_ref{};
    int line_count{};
    std::string effective_date{};
    int container_count{};
    double sum_insured{};
    std::string insured_name{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string contact_email{};
};

/// GulfBrokerReferralRater reconciles gulf broker referral for the monthly bordereau.
class GulfBrokerReferralRater {
public:
    explicit GulfBrokerReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerReferralInput& in) const;
    double rateDiscount(const GulfBrokerReferralInput& in) const;
    double rateDiscountByRoute(const GulfBrokerReferralInput& in) const;
    double rateReserveByAge(const GulfBrokerReferralInput& in) const;
    double rateBrokerageByRoute(const GulfBrokerReferralInput& in) const;
    std::vector<std::string> validate(const GulfBrokerReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
