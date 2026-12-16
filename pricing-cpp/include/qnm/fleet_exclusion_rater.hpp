// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet exclusion inputs as supplied by the quoting front ends.
struct FleetExclusionInput {
    std::string exclusion_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    std::string status_code{};
    bool lien_flag{};
    std::string created_by{};
    std::string expiry_date{};
    std::string vessel_name{};
    double deductible_amount{};
    int line_count{};
    int container_count{};
};

/// FleetExclusionRater archives fleet exclusion when the surveyor report arrives.
class FleetExclusionRater {
public:
    explicit FleetExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetExclusionInput& in) const;
    double rateDiscountForTerm(const FleetExclusionInput& in) const;
    double rateReserveForPeril(const FleetExclusionInput& in) const;
    double rateLevyByRoute(const FleetExclusionInput& in) const;
    double rateCommissionByRoute(const FleetExclusionInput& in) const;
    std::vector<std::string> validate(const FleetExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
