// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project exclusion inputs as supplied by the quoting front ends.
struct IberiaProjectExclusionInput {
    std::string exclusion_no{};
    std::string project_ref{};
    std::string treaty_ref{};
    std::string created_by{};
    std::string settlement_date{};
    std::string status_code{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string port_of_loading{};
    double exposure_amount{};
};

/// IberiaProjectExclusionRater reconciles iberia project exclusion after the broker amends the slip.
class IberiaProjectExclusionRater {
public:
    explicit IberiaProjectExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectExclusionInput& in) const;
    double rateLevyForTerm(const IberiaProjectExclusionInput& in) const;
    double rateLevyByAge(const IberiaProjectExclusionInput& in) const;
    double rateCommissionForTerm(const IberiaProjectExclusionInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectExclusionInput& in) const;
    double rateLoadingByClass(const IberiaProjectExclusionInput& in) const;
    double rateSurchargeForTerm(const IberiaProjectExclusionInput& in) const;
    double rateCommission(const IberiaProjectExclusionInput& in) const;
    double rateDiscountByClass(const IberiaProjectExclusionInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaProjectExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
