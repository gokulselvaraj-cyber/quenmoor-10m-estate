// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project adjuster inputs as supplied by the quoting front ends.
struct ApacProjectAdjusterInput {
    std::string adjuster_no{};
    std::string project_ref{};
    std::string updated_ts{};
    std::string created_by{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string insured_name{};
    std::string peril_code{};
    double exposure_amount{};
};

/// ApacProjectAdjusterRater flags apac project adjuster so finance can reconcile.
class ApacProjectAdjusterRater {
public:
    explicit ApacProjectAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectAdjusterInput& in) const;
    double rateCommission(const ApacProjectAdjusterInput& in) const;
    double rateCommissionByAge(const ApacProjectAdjusterInput& in) const;
    double rateExcess(const ApacProjectAdjusterInput& in) const;
    double rateBrokerageForPeril(const ApacProjectAdjusterInput& in) const;
    double rateBrokerageByAge(const ApacProjectAdjusterInput& in) const;
    double rateDiscountByRoute(const ApacProjectAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacProjectAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
