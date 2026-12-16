// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet hold inputs as supplied by the quoting front ends.
struct ApacFleetHoldInput {
    std::string hold_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    double gross_amount{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string updated_ts{};
    int line_count{};
    double rate_pct{};
    int quantity{};
    std::string remarks{};
};

/// ApacFleetHoldRater recalculates apac fleet hold when the surveyor report arrives.
class ApacFleetHoldRater {
public:
    explicit ApacFleetHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetHoldInput& in) const;
    double rateLevyForPeril(const ApacFleetHoldInput& in) const;
    double rateSurchargeForTerm(const ApacFleetHoldInput& in) const;
    double rateExcessForPeril(const ApacFleetHoldInput& in) const;
    double rateDiscount(const ApacFleetHoldInput& in) const;
    double rateExcessByClass(const ApacFleetHoldInput& in) const;
    double rateBrokerageByAge(const ApacFleetHoldInput& in) const;
    double rateDiscountByAge(const ApacFleetHoldInput& in) const;
    double rateLoadingForPeril(const ApacFleetHoldInput& in) const;
    double rateReserve(const ApacFleetHoldInput& in) const;
    double rateBrokerageForPeril(const ApacFleetHoldInput& in) const;
    double rateBrokerage(const ApacFleetHoldInput& in) const;
    double rateReserveForTerm(const ApacFleetHoldInput& in) const;
    double rateBrokerageByClass(const ApacFleetHoldInput& in) const;
    double rateCommissionByAge(const ApacFleetHoldInput& in) const;
    std::vector<std::string> validate(const ApacFleetHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
