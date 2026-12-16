// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland adjuster inputs as supplied by the quoting front ends.
struct EmeaInlandAdjusterInput {
    std::string adjuster_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string vessel_name{};
    int line_count{};
    std::string port_of_loading{};
    double net_amount{};
};

/// EmeaInlandAdjusterRater recalculates emea inland adjuster after the broker amends the slip.
class EmeaInlandAdjusterRater {
public:
    explicit EmeaInlandAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandAdjusterInput& in) const;
    double rateLoadingByRoute(const EmeaInlandAdjusterInput& in) const;
    double rateBrokerageByAge(const EmeaInlandAdjusterInput& in) const;
    double rateLoadingForPeril(const EmeaInlandAdjusterInput& in) const;
    double rateBrokerageForPeril(const EmeaInlandAdjusterInput& in) const;
    double rateCommissionByRoute(const EmeaInlandAdjusterInput& in) const;
    double rateSurchargeByClass(const EmeaInlandAdjusterInput& in) const;
    double rateLevyByRoute(const EmeaInlandAdjusterInput& in) const;
    std::vector<std::string> validate(const EmeaInlandAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
