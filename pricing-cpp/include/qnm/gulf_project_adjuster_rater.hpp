// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project adjuster inputs as supplied by the quoting front ends.
struct GulfProjectAdjusterInput {
    std::string adjuster_no{};
    std::string project_ref{};
    std::string insured_name{};
    double rate_pct{};
    int container_count{};
    std::string settlement_date{};
    double gross_amount{};
    std::string remarks{};
    std::string currency_code{};
    std::string updated_ts{};
    double gross_weight_kg{};
};

/// GulfProjectAdjusterRater extracts gulf project adjuster ahead of the audit cut-off.
class GulfProjectAdjusterRater {
public:
    explicit GulfProjectAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectAdjusterInput& in) const;
    double rateSurcharge(const GulfProjectAdjusterInput& in) const;
    double rateCommissionByAge(const GulfProjectAdjusterInput& in) const;
    double rateLevyByAge(const GulfProjectAdjusterInput& in) const;
    double rateDiscountForPeril(const GulfProjectAdjusterInput& in) const;
    double rateCommissionForPeril(const GulfProjectAdjusterInput& in) const;
    double rateReserveByAge(const GulfProjectAdjusterInput& in) const;
    double rateReserveForTerm(const GulfProjectAdjusterInput& in) const;
    double rateExcess(const GulfProjectAdjusterInput& in) const;
    double rateExcessByAge(const GulfProjectAdjusterInput& in) const;
    double rateExcessByClass(const GulfProjectAdjusterInput& in) const;
    double rateExcessForPeril(const GulfProjectAdjusterInput& in) const;
    double rateLoadingByAge(const GulfProjectAdjusterInput& in) const;
    double rateLevyByRoute(const GulfProjectAdjusterInput& in) const;
    double rateDiscountByRoute(const GulfProjectAdjusterInput& in) const;
    std::vector<std::string> validate(const GulfProjectAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
