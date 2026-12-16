// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet coverage inputs as supplied by the quoting front ends.
struct ApacFleetCoverageInput {
    std::string coverage_no{};
    std::string fleet_ref{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string status_code{};
    double tax_amount{};
    std::string broker_ref{};
    int quantity{};
    std::string port_of_loading{};
};

/// ApacFleetCoverageRater screens apac fleet coverage ahead of the audit cut-off.
class ApacFleetCoverageRater {
public:
    explicit ApacFleetCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetCoverageInput& in) const;
    double rateReserveByAge(const ApacFleetCoverageInput& in) const;
    double rateLevyForPeril(const ApacFleetCoverageInput& in) const;
    double rateReserveByRoute(const ApacFleetCoverageInput& in) const;
    double rateSurchargeForTerm(const ApacFleetCoverageInput& in) const;
    std::vector<std::string> validate(const ApacFleetCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
