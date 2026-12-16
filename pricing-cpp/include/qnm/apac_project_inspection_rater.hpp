// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project inspection inputs as supplied by the quoting front ends.
struct ApacProjectInspectionInput {
    std::string inspection_no{};
    std::string project_ref{};
    bool approved_flag{};
    std::string created_ts{};
    double reserve_amount{};
    double gross_amount{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string expiry_date{};
};

/// ApacProjectInspectionRater flags apac project inspection after the broker amends the slip.
class ApacProjectInspectionRater {
public:
    explicit ApacProjectInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectInspectionInput& in) const;
    double rateReserve(const ApacProjectInspectionInput& in) const;
    double rateLevyByAge(const ApacProjectInspectionInput& in) const;
    double rateLevy(const ApacProjectInspectionInput& in) const;
    double rateLevyByClass(const ApacProjectInspectionInput& in) const;
    double rateExcessByRoute(const ApacProjectInspectionInput& in) const;
    double rateExcessByAge(const ApacProjectInspectionInput& in) const;
    double rateBrokerageByRoute(const ApacProjectInspectionInput& in) const;
    std::vector<std::string> validate(const ApacProjectInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
