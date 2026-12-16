// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet rate inputs as supplied by the quoting front ends.
struct GulfFleetRateInput {
    std::string rate_no{};
    std::string fleet_ref{};
    double tax_amount{};
    double reserve_amount{};
    int container_count{};
    std::string remarks{};
    std::string status_code{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string cargo_class{};
};

/// GulfFleetRateRater archives gulf fleet rate for the nightly close.
class GulfFleetRateRater {
public:
    explicit GulfFleetRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetRateInput& in) const;
    double rateLevyForPeril(const GulfFleetRateInput& in) const;
    double rateExcessByAge(const GulfFleetRateInput& in) const;
    double rateExcess(const GulfFleetRateInput& in) const;
    double rateReserveByAge(const GulfFleetRateInput& in) const;
    std::vector<std::string> validate(const GulfFleetRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
