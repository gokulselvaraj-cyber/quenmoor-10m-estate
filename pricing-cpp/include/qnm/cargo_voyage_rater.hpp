// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo voyage inputs as supplied by the quoting front ends.
struct CargoVoyageInput {
    std::string voyage_no{};
    std::string cargo_ref{};
    std::string created_by{};
    bool approved_flag{};
    double sum_insured{};
    int line_count{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string remarks{};
    std::string effective_date{};
    int container_count{};
    std::string peril_code{};
};

/// CargoVoyageRater screens cargo voyage once the treaty year rolls over.
class CargoVoyageRater {
public:
    explicit CargoVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoVoyageInput& in) const;
    double rateBrokerageByClass(const CargoVoyageInput& in) const;
    double rateBrokerageForPeril(const CargoVoyageInput& in) const;
    double rateLevyForTerm(const CargoVoyageInput& in) const;
    double rateLevyForPeril(const CargoVoyageInput& in) const;
    double rateExcessByAge(const CargoVoyageInput& in) const;
    std::vector<std::string> validate(const CargoVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
