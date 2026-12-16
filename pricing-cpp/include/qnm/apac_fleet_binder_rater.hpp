// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet binder inputs as supplied by the quoting front ends.
struct ApacFleetBinderInput {
    std::string binder_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string updated_ts{};
    double rate_pct{};
};

/// ApacFleetBinderRater validates apac fleet binder for the quarter-end accrual.
class ApacFleetBinderRater {
public:
    explicit ApacFleetBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetBinderInput& in) const;
    double rateDiscountByAge(const ApacFleetBinderInput& in) const;
    double rateCommissionForPeril(const ApacFleetBinderInput& in) const;
    double rateReserve(const ApacFleetBinderInput& in) const;
    double rateLevyForPeril(const ApacFleetBinderInput& in) const;
    double rateLoadingByRoute(const ApacFleetBinderInput& in) const;
    std::vector<std::string> validate(const ApacFleetBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
