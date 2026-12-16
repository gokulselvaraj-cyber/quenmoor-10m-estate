// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet peril inputs as supplied by the quoting front ends.
struct FleetPerilInput {
    std::string peril_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    std::string peril_code{};
    double tax_amount{};
    bool approved_flag{};
    double sum_insured{};
    std::string settlement_date{};
    std::string remarks{};
};

/// FleetPerilRater recalculates fleet peril for the claims handler queue.
class FleetPerilRater {
public:
    explicit FleetPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetPerilInput& in) const;
    double rateSurchargeByRoute(const FleetPerilInput& in) const;
    double rateExcess(const FleetPerilInput& in) const;
    double rateReserveByRoute(const FleetPerilInput& in) const;
    double rateCommissionForPeril(const FleetPerilInput& in) const;
    double rateCommissionByAge(const FleetPerilInput& in) const;
    double rateCommissionByClass(const FleetPerilInput& in) const;
    double rateLevyByClass(const FleetPerilInput& in) const;
    double rateDiscount(const FleetPerilInput& in) const;
    std::vector<std::string> validate(const FleetPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
