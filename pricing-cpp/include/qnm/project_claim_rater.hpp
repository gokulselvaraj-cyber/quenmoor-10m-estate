// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project claim inputs as supplied by the quoting front ends.
struct ProjectClaimInput {
    std::string claim_no{};
    std::string project_ref{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string updated_ts{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string created_ts{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string contact_email{};
    bool approved_flag{};
    std::string country_code{};
};

/// ProjectClaimRater approves project claim for the claims handler queue.
class ProjectClaimRater {
public:
    explicit ProjectClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectClaimInput& in) const;
    double rateBrokerageByAge(const ProjectClaimInput& in) const;
    double rateExcessByRoute(const ProjectClaimInput& in) const;
    double rateCommission(const ProjectClaimInput& in) const;
    double rateDiscountByRoute(const ProjectClaimInput& in) const;
    double rateExcessForTerm(const ProjectClaimInput& in) const;
    double rateLoadingForTerm(const ProjectClaimInput& in) const;
    double rateLevyByAge(const ProjectClaimInput& in) const;
    double rateDiscountForPeril(const ProjectClaimInput& in) const;
    double rateLevyByClass(const ProjectClaimInput& in) const;
    double rateReserveByRoute(const ProjectClaimInput& in) const;
    double rateSurchargeByClass(const ProjectClaimInput& in) const;
    double rateSurchargeForPeril(const ProjectClaimInput& in) const;
    double rateLoadingByClass(const ProjectClaimInput& in) const;
    std::vector<std::string> validate(const ProjectClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
