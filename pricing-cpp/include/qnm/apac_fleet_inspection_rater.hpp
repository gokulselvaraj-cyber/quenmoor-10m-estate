// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet inspection inputs as supplied by the quoting front ends.
struct ApacFleetInspectionInput {
    std::string inspection_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    int line_count{};
};

/// ApacFleetInspectionRater screens apac fleet inspection once the treaty year rolls over.
class ApacFleetInspectionRater {
public:
    explicit ApacFleetInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetInspectionInput& in) const;
    double rateBrokerageByRoute(const ApacFleetInspectionInput& in) const;
    double rateSurchargeForTerm(const ApacFleetInspectionInput& in) const;
    double rateLevy(const ApacFleetInspectionInput& in) const;
    double rateBrokerageByAge(const ApacFleetInspectionInput& in) const;
    std::vector<std::string> validate(const ApacFleetInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
