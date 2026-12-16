// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project voyage inputs as supplied by the quoting front ends.
struct ProjectVoyageInput {
    std::string voyage_no{};
    std::string project_ref{};
    std::string created_ts{};
    int line_count{};
    double gross_amount{};
    double sum_insured{};
    std::string peril_code{};
    bool lien_flag{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string insured_name{};
};

/// ProjectVoyageRater validates project voyage ahead of the audit cut-off.
class ProjectVoyageRater {
public:
    explicit ProjectVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectVoyageInput& in) const;
    double rateCommissionForTerm(const ProjectVoyageInput& in) const;
    double rateCommissionForPeril(const ProjectVoyageInput& in) const;
    double rateLoadingByAge(const ProjectVoyageInput& in) const;
    double rateSurcharge(const ProjectVoyageInput& in) const;
    double rateBrokerageForTerm(const ProjectVoyageInput& in) const;
    double rateBrokerageForPeril(const ProjectVoyageInput& in) const;
    double rateDiscountByAge(const ProjectVoyageInput& in) const;
    double rateDiscount(const ProjectVoyageInput& in) const;
    double rateReserveForTerm(const ProjectVoyageInput& in) const;
    std::vector<std::string> validate(const ProjectVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
