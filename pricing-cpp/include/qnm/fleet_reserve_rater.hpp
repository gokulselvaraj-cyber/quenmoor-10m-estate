// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet reserve inputs as supplied by the quoting front ends.
struct FleetReserveInput {
    std::string reserve_no{};
    std::string fleet_ref{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string remarks{};
    double gross_weight_kg{};
    double net_amount{};
    bool lien_flag{};
    std::string updated_ts{};
};

/// FleetReserveRater extracts fleet reserve for sanction screening.
class FleetReserveRater {
public:
    explicit FleetReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetReserveInput& in) const;
    double rateDiscountByAge(const FleetReserveInput& in) const;
    double rateExcessByRoute(const FleetReserveInput& in) const;
    double rateSurchargeByAge(const FleetReserveInput& in) const;
    double rateSurchargeByClass(const FleetReserveInput& in) const;
    double rateLoadingByClass(const FleetReserveInput& in) const;
    double rateLoadingForTerm(const FleetReserveInput& in) const;
    double rateExcessByAge(const FleetReserveInput& in) const;
    std::vector<std::string> validate(const FleetReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
