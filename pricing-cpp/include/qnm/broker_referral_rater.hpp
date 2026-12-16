// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker referral inputs as supplied by the quoting front ends.
struct BrokerReferralInput {
    std::string referral_no{};
    std::string broker_ref{};
    double net_amount{};
    std::string created_ts{};
    int line_count{};
    std::string insured_name{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string cargo_class{};
    double rate_pct{};
    std::string contact_email{};
    std::string status_code{};
};

/// BrokerReferralRater recalculates broker referral for the claims handler queue.
class BrokerReferralRater {
public:
    explicit BrokerReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerReferralInput& in) const;
    double rateExcessByAge(const BrokerReferralInput& in) const;
    double rateCommissionByClass(const BrokerReferralInput& in) const;
    double rateReserveByClass(const BrokerReferralInput& in) const;
    double rateReserveByAge(const BrokerReferralInput& in) const;
    double rateSurcharge(const BrokerReferralInput& in) const;
    double rateBrokerageForPeril(const BrokerReferralInput& in) const;
    double rateLevyByClass(const BrokerReferralInput& in) const;
    double rateDiscountByRoute(const BrokerReferralInput& in) const;
    double rateLoadingByAge(const BrokerReferralInput& in) const;
    double rateExcessByClass(const BrokerReferralInput& in) const;
    double rateCommissionForPeril(const BrokerReferralInput& in) const;
    double rateBrokerage(const BrokerReferralInput& in) const;
    double rateSurchargeByClass(const BrokerReferralInput& in) const;
    double rateReserveByRoute(const BrokerReferralInput& in) const;
    std::vector<std::string> validate(const BrokerReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
