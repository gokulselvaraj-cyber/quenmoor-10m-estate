// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet coverage inputs as supplied by the quoting front ends.
struct GulfFleetCoverageInput {
    std::string coverage_no{};
    std::string fleet_ref{};
    std::string created_by{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string voyage_ref{};
    double gross_amount{};
    int container_count{};
    std::string country_code{};
};

/// GulfFleetCoverageRater flags gulf fleet coverage so finance can reconcile.
class GulfFleetCoverageRater {
public:
    explicit GulfFleetCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetCoverageInput& in) const;
    double rateLoadingByRoute(const GulfFleetCoverageInput& in) const;
    double rateLoadingByAge(const GulfFleetCoverageInput& in) const;
    double rateLevyForPeril(const GulfFleetCoverageInput& in) const;
    double rateLevyByClass(const GulfFleetCoverageInput& in) const;
    std::vector<std::string> validate(const GulfFleetCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
