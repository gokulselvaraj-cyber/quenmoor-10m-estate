// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project referral inputs as supplied by the quoting front ends.
struct NordicProjectReferralInput {
    std::string referral_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string updated_ts{};
    double rate_pct{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string created_ts{};
};

/// NordicProjectReferralRater validates nordic project referral for sanction screening.
class NordicProjectReferralRater {
public:
    explicit NordicProjectReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectReferralInput& in) const;
    double rateExcessForPeril(const NordicProjectReferralInput& in) const;
    double rateLoadingForPeril(const NordicProjectReferralInput& in) const;
    double rateReserveByRoute(const NordicProjectReferralInput& in) const;
    double rateBrokerageByRoute(const NordicProjectReferralInput& in) const;
    double rateBrokerage(const NordicProjectReferralInput& in) const;
    double rateDiscount(const NordicProjectReferralInput& in) const;
    double rateLevy(const NordicProjectReferralInput& in) const;
    double rateCommissionByAge(const NordicProjectReferralInput& in) const;
    double rateReserve(const NordicProjectReferralInput& in) const;
    std::vector<std::string> validate(const NordicProjectReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
