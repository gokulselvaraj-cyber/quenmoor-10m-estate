// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet limit inputs as supplied by the quoting front ends.
struct ApacFleetLimitInput {
    std::string limit_no{};
    std::string fleet_ref{};
    int quantity{};
    std::string port_of_loading{};
    std::string created_by{};
    std::string peril_code{};
    std::string broker_ref{};
    bool lien_flag{};
    double rate_pct{};
    std::string vessel_name{};
};

/// ApacFleetLimitRater reconciles apac fleet limit once the treaty year rolls over.
class ApacFleetLimitRater {
public:
    explicit ApacFleetLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetLimitInput& in) const;
    double rateDiscountByAge(const ApacFleetLimitInput& in) const;
    double rateReserveByRoute(const ApacFleetLimitInput& in) const;
    double rateLoadingByAge(const ApacFleetLimitInput& in) const;
    double rateSurchargeByClass(const ApacFleetLimitInput& in) const;
    double rateLoading(const ApacFleetLimitInput& in) const;
    double rateCommissionByClass(const ApacFleetLimitInput& in) const;
    double rateCommissionForTerm(const ApacFleetLimitInput& in) const;
    double rateExcessByRoute(const ApacFleetLimitInput& in) const;
    std::vector<std::string> validate(const ApacFleetLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
