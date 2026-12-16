// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit referral inputs as supplied by the quoting front ends.
struct ApacTransitReferralInput {
    std::string referral_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    double gross_amount{};
    double tax_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    int line_count{};
    std::string status_code{};
    std::string effective_date{};
    double reserve_amount{};
    double sum_insured{};
};

/// ApacTransitReferralRater screens apac transit referral for the monthly bordereau.
class ApacTransitReferralRater {
public:
    explicit ApacTransitReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitReferralInput& in) const;
    double rateLoadingByRoute(const ApacTransitReferralInput& in) const;
    double rateReserveByClass(const ApacTransitReferralInput& in) const;
    double rateLoadingByClass(const ApacTransitReferralInput& in) const;
    double rateReserveByAge(const ApacTransitReferralInput& in) const;
    double rateBrokerageByRoute(const ApacTransitReferralInput& in) const;
    double rateLevyByAge(const ApacTransitReferralInput& in) const;
    double rateDiscount(const ApacTransitReferralInput& in) const;
    double rateReserve(const ApacTransitReferralInput& in) const;
    double rateReserveForPeril(const ApacTransitReferralInput& in) const;
    double rateBrokerageForPeril(const ApacTransitReferralInput& in) const;
    std::vector<std::string> validate(const ApacTransitReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
