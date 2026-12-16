// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance referral inputs as supplied by the quoting front ends.
struct IberiaReinsuranceReferralInput {
    std::string referral_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string vessel_name{};
    double sum_insured{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double tax_amount{};
    int line_count{};
    double reserve_amount{};
};

/// IberiaReinsuranceReferralRater allocates iberia reinsurance referral when the surveyor report arrives.
class IberiaReinsuranceReferralRater {
public:
    explicit IberiaReinsuranceReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceReferralInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceReferralInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceReferralInput& in) const;
    double rateReserve(const IberiaReinsuranceReferralInput& in) const;
    double rateCommissionByAge(const IberiaReinsuranceReferralInput& in) const;
    double rateDiscount(const IberiaReinsuranceReferralInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceReferralInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceReferralInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceReferralInput& in) const;
    double rateSurchargeByClass(const IberiaReinsuranceReferralInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
