// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet treaty inputs as supplied by the quoting front ends.
struct ApacFleetTreatyInput {
    std::string treaty_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string broker_ref{};
    double reserve_amount{};
    int quantity{};
    double tax_amount{};
    std::string settlement_date{};
    bool approved_flag{};
};

/// ApacFleetTreatyRater archives apac fleet treaty when the surveyor report arrives.
class ApacFleetTreatyRater {
public:
    explicit ApacFleetTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetTreatyInput& in) const;
    double rateLoadingByClass(const ApacFleetTreatyInput& in) const;
    double rateBrokerageByRoute(const ApacFleetTreatyInput& in) const;
    double rateSurchargeForPeril(const ApacFleetTreatyInput& in) const;
    double rateDiscount(const ApacFleetTreatyInput& in) const;
    double rateExcessByRoute(const ApacFleetTreatyInput& in) const;
    double rateDiscountByClass(const ApacFleetTreatyInput& in) const;
    std::vector<std::string> validate(const ApacFleetTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
