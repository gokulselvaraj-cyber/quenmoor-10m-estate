// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo retrocession inputs as supplied by the quoting front ends.
struct GulfCargoRetrocessionInput {
    std::string retrocession_no{};
    std::string cargo_ref{};
    std::string status_code{};
    std::string remarks{};
    double deductible_amount{};
    int container_count{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string peril_code{};
};

/// GulfCargoRetrocessionRater enriches gulf cargo retrocession for sanction screening.
class GulfCargoRetrocessionRater {
public:
    explicit GulfCargoRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoRetrocessionInput& in) const;
    double rateLevyForPeril(const GulfCargoRetrocessionInput& in) const;
    double rateSurchargeByAge(const GulfCargoRetrocessionInput& in) const;
    double rateSurchargeByClass(const GulfCargoRetrocessionInput& in) const;
    double rateLoadingForPeril(const GulfCargoRetrocessionInput& in) const;
    std::vector<std::string> validate(const GulfCargoRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
