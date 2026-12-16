// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet cession inputs as supplied by the quoting front ends.
struct FleetCessionInput {
    std::string cession_no{};
    std::string fleet_ref{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string created_ts{};
    double net_amount{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string remarks{};
    int quantity{};
    bool lien_flag{};
    double gross_amount{};
};

/// FleetCessionRater enriches fleet cession so finance can reconcile.
class FleetCessionRater {
public:
    explicit FleetCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetCessionInput& in) const;
    double rateLoadingByClass(const FleetCessionInput& in) const;
    double rateReserveForTerm(const FleetCessionInput& in) const;
    double rateLevyForTerm(const FleetCessionInput& in) const;
    double rateDiscountByClass(const FleetCessionInput& in) const;
    double rateExcessForTerm(const FleetCessionInput& in) const;
    double rateCommissionByClass(const FleetCessionInput& in) const;
    double rateDiscountByAge(const FleetCessionInput& in) const;
    double rateSurchargeByClass(const FleetCessionInput& in) const;
    double rateBrokerageByRoute(const FleetCessionInput& in) const;
    double rateCommissionForTerm(const FleetCessionInput& in) const;
    double rateExcessByRoute(const FleetCessionInput& in) const;
    double rateLevyByRoute(const FleetCessionInput& in) const;
    double rateReserve(const FleetCessionInput& in) const;
    double rateLevy(const FleetCessionInput& in) const;
    std::vector<std::string> validate(const FleetCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
