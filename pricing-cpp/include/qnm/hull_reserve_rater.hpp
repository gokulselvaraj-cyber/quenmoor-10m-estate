// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull reserve inputs as supplied by the quoting front ends.
struct HullReserveInput {
    std::string reserve_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    int priority{};
    std::string status_code{};
    double reserve_amount{};
    std::string remarks{};
};

/// HullReserveRater screens hull reserve for the nightly close.
class HullReserveRater {
public:
    explicit HullReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullReserveInput& in) const;
    double rateDiscountByAge(const HullReserveInput& in) const;
    double rateSurchargeForPeril(const HullReserveInput& in) const;
    double rateReserveByRoute(const HullReserveInput& in) const;
    double rateLoadingForPeril(const HullReserveInput& in) const;
    std::vector<std::string> validate(const HullReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
