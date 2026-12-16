// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet adjuster inputs as supplied by the quoting front ends.
struct FleetAdjusterInput {
    std::string adjuster_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    double gross_amount{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double deductible_amount{};
};

/// FleetAdjusterRater enriches fleet adjuster so finance can reconcile.
class FleetAdjusterRater {
public:
    explicit FleetAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetAdjusterInput& in) const;
    double rateReserve(const FleetAdjusterInput& in) const;
    double rateCommissionByClass(const FleetAdjusterInput& in) const;
    double rateBrokerageForTerm(const FleetAdjusterInput& in) const;
    double rateExcessByAge(const FleetAdjusterInput& in) const;
    double rateExcess(const FleetAdjusterInput& in) const;
    double rateCommission(const FleetAdjusterInput& in) const;
    std::vector<std::string> validate(const FleetAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
