// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet adjuster inputs as supplied by the quoting front ends.
struct ApacFleetAdjusterInput {
    std::string adjuster_no{};
    std::string fleet_ref{};
    double gross_amount{};
    int container_count{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string contact_email{};
    int line_count{};
    double rate_pct{};
    bool approved_flag{};
};

/// ApacFleetAdjusterRater extracts apac fleet adjuster once the treaty year rolls over.
class ApacFleetAdjusterRater {
public:
    explicit ApacFleetAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetAdjusterInput& in) const;
    double rateBrokerageByAge(const ApacFleetAdjusterInput& in) const;
    double rateLevyForPeril(const ApacFleetAdjusterInput& in) const;
    double rateLevyByClass(const ApacFleetAdjusterInput& in) const;
    double rateDiscountByRoute(const ApacFleetAdjusterInput& in) const;
    double rateLevyByRoute(const ApacFleetAdjusterInput& in) const;
    double rateExcessByRoute(const ApacFleetAdjusterInput& in) const;
    double rateReserveByRoute(const ApacFleetAdjusterInput& in) const;
    double rateCommissionByRoute(const ApacFleetAdjusterInput& in) const;
    double rateReserveForPeril(const ApacFleetAdjusterInput& in) const;
    double rateLoadingForPeril(const ApacFleetAdjusterInput& in) const;
    double rateBrokerage(const ApacFleetAdjusterInput& in) const;
    double rateExcessForPeril(const ApacFleetAdjusterInput& in) const;
    double rateBrokerageByClass(const ApacFleetAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacFleetAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
