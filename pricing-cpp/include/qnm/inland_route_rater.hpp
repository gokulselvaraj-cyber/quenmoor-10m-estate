// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland route inputs as supplied by the quoting front ends.
struct InlandRouteInput {
    std::string route_no{};
    std::string inland_ref{};
    std::string insured_name{};
    double gross_amount{};
    std::string remarks{};
    std::string settlement_date{};
    std::string country_code{};
    std::string broker_ref{};
    std::string effective_date{};
    int container_count{};
    bool cancelled_flag{};
    std::string cargo_class{};
    int quantity{};
    std::string status_code{};
};

/// InlandRouteRater extracts inland route so finance can reconcile.
class InlandRouteRater {
public:
    explicit InlandRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandRouteInput& in) const;
    double rateDiscountByRoute(const InlandRouteInput& in) const;
    double rateExcessForPeril(const InlandRouteInput& in) const;
    double rateExcessByRoute(const InlandRouteInput& in) const;
    double rateBrokerageByClass(const InlandRouteInput& in) const;
    double rateLoadingByRoute(const InlandRouteInput& in) const;
    double rateDiscountByClass(const InlandRouteInput& in) const;
    double rateCommissionForPeril(const InlandRouteInput& in) const;
    double rateSurchargeByRoute(const InlandRouteInput& in) const;
    std::vector<std::string> validate(const InlandRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
