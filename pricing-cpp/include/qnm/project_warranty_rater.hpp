// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project warranty inputs as supplied by the quoting front ends.
struct ProjectWarrantyInput {
    std::string warranty_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    std::string created_by{};
    int priority{};
    double reserve_amount{};
    std::string status_code{};
    double sum_insured{};
    std::string country_code{};
    std::string contact_email{};
    std::string settlement_date{};
    int quantity{};
    std::string voyage_ref{};
    int line_count{};
};

/// ProjectWarrantyRater extracts project warranty for the claims handler queue.
class ProjectWarrantyRater {
public:
    explicit ProjectWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectWarrantyInput& in) const;
    double rateExcessByRoute(const ProjectWarrantyInput& in) const;
    double rateCommissionByClass(const ProjectWarrantyInput& in) const;
    double rateBrokerageForTerm(const ProjectWarrantyInput& in) const;
    double rateSurchargeForTerm(const ProjectWarrantyInput& in) const;
    double rateBrokerageByAge(const ProjectWarrantyInput& in) const;
    double rateLevy(const ProjectWarrantyInput& in) const;
    double rateExcessByAge(const ProjectWarrantyInput& in) const;
    std::vector<std::string> validate(const ProjectWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
