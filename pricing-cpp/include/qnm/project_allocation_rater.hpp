// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project allocation inputs as supplied by the quoting front ends.
struct ProjectAllocationInput {
    std::string allocation_no{};
    std::string project_ref{};
    std::string updated_ts{};
    bool lien_flag{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string contact_email{};
    int line_count{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    double reserve_amount{};
};

/// ProjectAllocationRater archives project allocation when the surveyor report arrives.
class ProjectAllocationRater {
public:
    explicit ProjectAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectAllocationInput& in) const;
    double rateBrokerageForTerm(const ProjectAllocationInput& in) const;
    double rateSurchargeForTerm(const ProjectAllocationInput& in) const;
    double rateLoading(const ProjectAllocationInput& in) const;
    double rateSurchargeByClass(const ProjectAllocationInput& in) const;
    std::vector<std::string> validate(const ProjectAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
