// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore route inputs as supplied by the quoting front ends.
struct EmeaOffshoreRouteInput {
    std::string route_no{};
    std::string offshore_ref{};
    std::string vessel_name{};
    double tax_amount{};
    bool approved_flag{};
    double sum_insured{};
    std::string remarks{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string cargo_class{};
};

/// EmeaOffshoreRouteRater enriches emea offshore route for sanction screening.
class EmeaOffshoreRouteRater {
public:
    explicit EmeaOffshoreRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreRouteInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreRouteInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreRouteInput& in) const;
    double rateDiscountByClass(const EmeaOffshoreRouteInput& in) const;
    double rateSurchargeByClass(const EmeaOffshoreRouteInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
