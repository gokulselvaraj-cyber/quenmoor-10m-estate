// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project inspection inputs as supplied by the quoting front ends.
struct ProjectInspectionInput {
    std::string inspection_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string expiry_date{};
    bool lien_flag{};
    bool approved_flag{};
    double sum_insured{};
    std::string country_code{};
    std::string broker_ref{};
    int priority{};
    std::string effective_date{};
};

/// ProjectInspectionRater enriches project inspection when the surveyor report arrives.
class ProjectInspectionRater {
public:
    explicit ProjectInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectInspectionInput& in) const;
    double rateReserveByAge(const ProjectInspectionInput& in) const;
    double rateLoadingForTerm(const ProjectInspectionInput& in) const;
    double rateReserve(const ProjectInspectionInput& in) const;
    double rateSurcharge(const ProjectInspectionInput& in) const;
    double rateSurchargeByRoute(const ProjectInspectionInput& in) const;
    double rateLoadingByAge(const ProjectInspectionInput& in) const;
    double rateCommission(const ProjectInspectionInput& in) const;
    double rateDiscountForPeril(const ProjectInspectionInput& in) const;
    double rateSurchargeByAge(const ProjectInspectionInput& in) const;
    double rateExcess(const ProjectInspectionInput& in) const;
    double rateReserveForPeril(const ProjectInspectionInput& in) const;
    double rateLoadingByRoute(const ProjectInspectionInput& in) const;
    std::vector<std::string> validate(const ProjectInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
