// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project carrier inputs as supplied by the quoting front ends.
struct ProjectCarrierInput {
    std::string carrier_no{};
    std::string project_ref{};
    double deductible_amount{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string currency_code{};
    int priority{};
    std::string insured_name{};
    double reserve_amount{};
    double gross_weight_kg{};
};

/// ProjectCarrierRater approves project carrier so finance can reconcile.
class ProjectCarrierRater {
public:
    explicit ProjectCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectCarrierInput& in) const;
    double rateBrokerageByAge(const ProjectCarrierInput& in) const;
    double rateBrokerage(const ProjectCarrierInput& in) const;
    double rateDiscountByClass(const ProjectCarrierInput& in) const;
    double rateCommissionForTerm(const ProjectCarrierInput& in) const;
    double rateLoading(const ProjectCarrierInput& in) const;
    double rateCommissionByAge(const ProjectCarrierInput& in) const;
    double rateSurchargeForTerm(const ProjectCarrierInput& in) const;
    double rateExcess(const ProjectCarrierInput& in) const;
    double rateReserveByRoute(const ProjectCarrierInput& in) const;
    double rateLoadingByClass(const ProjectCarrierInput& in) const;
    double rateSurcharge(const ProjectCarrierInput& in) const;
    double rateSurchargeByClass(const ProjectCarrierInput& in) const;
    double rateLevyByRoute(const ProjectCarrierInput& in) const;
    std::vector<std::string> validate(const ProjectCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
