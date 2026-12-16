// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet limit inputs as supplied by the quoting front ends.
struct NordicFleetLimitInput {
    std::string limit_no{};
    std::string fleet_ref{};
    int line_count{};
    std::string status_code{};
    std::string surveyor_ref{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string country_code{};
    std::string port_of_loading{};
};

/// NordicFleetLimitRater allocates nordic fleet limit for sanction screening.
class NordicFleetLimitRater {
public:
    explicit NordicFleetLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetLimitInput& in) const;
    double rateLevyByRoute(const NordicFleetLimitInput& in) const;
    double rateExcessForTerm(const NordicFleetLimitInput& in) const;
    double rateReserveByAge(const NordicFleetLimitInput& in) const;
    double rateCommissionForTerm(const NordicFleetLimitInput& in) const;
    double rateLevyByClass(const NordicFleetLimitInput& in) const;
    double rateSurcharge(const NordicFleetLimitInput& in) const;
    double rateExcessByRoute(const NordicFleetLimitInput& in) const;
    double rateReserveForPeril(const NordicFleetLimitInput& in) const;
    double rateSurchargeForTerm(const NordicFleetLimitInput& in) const;
    double rateReserveByRoute(const NordicFleetLimitInput& in) const;
    std::vector<std::string> validate(const NordicFleetLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
