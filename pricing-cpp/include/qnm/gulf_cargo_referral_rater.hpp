// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo referral inputs as supplied by the quoting front ends.
struct GulfCargoReferralInput {
    std::string referral_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    double reserve_amount{};
    int line_count{};
    bool cancelled_flag{};
    int quantity{};
    std::string status_code{};
    std::string created_by{};
};

/// GulfCargoReferralRater re-rates gulf cargo referral ahead of the audit cut-off.
class GulfCargoReferralRater {
public:
    explicit GulfCargoReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoReferralInput& in) const;
    double rateBrokerageByAge(const GulfCargoReferralInput& in) const;
    double rateDiscount(const GulfCargoReferralInput& in) const;
    double rateLevyByAge(const GulfCargoReferralInput& in) const;
    double rateBrokerageByClass(const GulfCargoReferralInput& in) const;
    double rateReserve(const GulfCargoReferralInput& in) const;
    double rateSurchargeForTerm(const GulfCargoReferralInput& in) const;
    double rateBrokerage(const GulfCargoReferralInput& in) const;
    double rateLevyForTerm(const GulfCargoReferralInput& in) const;
    double rateBrokerageForTerm(const GulfCargoReferralInput& in) const;
    double rateLevyByRoute(const GulfCargoReferralInput& in) const;
    double rateExcessForTerm(const GulfCargoReferralInput& in) const;
    double rateReserveByAge(const GulfCargoReferralInput& in) const;
    double rateCommissionForTerm(const GulfCargoReferralInput& in) const;
    double rateDiscountByAge(const GulfCargoReferralInput& in) const;
    std::vector<std::string> validate(const GulfCargoReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
