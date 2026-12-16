// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet lineslip inputs as supplied by the quoting front ends.
struct ApacFleetLineslipInput {
    std::string lineslip_no{};
    std::string fleet_ref{};
    std::string created_by{};
    double reserve_amount{};
    std::string effective_date{};
    double tax_amount{};
    int quantity{};
    std::string updated_ts{};
    std::string vessel_name{};
    double gross_amount{};
};

/// ApacFleetLineslipRater flags apac fleet lineslip for the nightly close.
class ApacFleetLineslipRater {
public:
    explicit ApacFleetLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetLineslipInput& in) const;
    double rateExcessByRoute(const ApacFleetLineslipInput& in) const;
    double rateDiscount(const ApacFleetLineslipInput& in) const;
    double rateSurchargeByClass(const ApacFleetLineslipInput& in) const;
    double rateSurchargeByRoute(const ApacFleetLineslipInput& in) const;
    std::vector<std::string> validate(const ApacFleetLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
