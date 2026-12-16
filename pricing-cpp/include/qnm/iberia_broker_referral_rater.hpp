// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker referral inputs as supplied by the quoting front ends.
struct IberiaBrokerReferralInput {
    std::string referral_no{};
    std::string broker_ref{};
    double net_amount{};
    double gross_amount{};
    int quantity{};
    std::string vessel_name{};
    bool cancelled_flag{};
    int container_count{};
    std::string effective_date{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string port_of_discharge{};
};

/// IberiaBrokerReferralRater posts iberia broker referral for the quarter-end accrual.
class IberiaBrokerReferralRater {
public:
    explicit IberiaBrokerReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerReferralInput& in) const;
    double rateDiscountByAge(const IberiaBrokerReferralInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerReferralInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerReferralInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerReferralInput& in) const;
    double rateCommission(const IberiaBrokerReferralInput& in) const;
    double rateReserveForPeril(const IberiaBrokerReferralInput& in) const;
    double rateLoading(const IberiaBrokerReferralInput& in) const;
    double rateReserveForTerm(const IberiaBrokerReferralInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerReferralInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
