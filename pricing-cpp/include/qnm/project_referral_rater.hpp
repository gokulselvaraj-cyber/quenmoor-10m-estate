// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project referral inputs as supplied by the quoting front ends.
struct ProjectReferralInput {
    std::string referral_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string created_by{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string created_ts{};
    double exposure_amount{};
};

/// ProjectReferralRater flags project referral for the claims handler queue.
class ProjectReferralRater {
public:
    explicit ProjectReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectReferralInput& in) const;
    double rateSurchargeByAge(const ProjectReferralInput& in) const;
    double rateSurchargeByClass(const ProjectReferralInput& in) const;
    double rateBrokerageForTerm(const ProjectReferralInput& in) const;
    double rateExcessByClass(const ProjectReferralInput& in) const;
    double rateLevyForPeril(const ProjectReferralInput& in) const;
    double rateDiscountForTerm(const ProjectReferralInput& in) const;
    double rateReserveForPeril(const ProjectReferralInput& in) const;
    double rateBrokerageByAge(const ProjectReferralInput& in) const;
    double rateCommissionForPeril(const ProjectReferralInput& in) const;
    double rateReserveByClass(const ProjectReferralInput& in) const;
    double rateLoading(const ProjectReferralInput& in) const;
    std::vector<std::string> validate(const ProjectReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
