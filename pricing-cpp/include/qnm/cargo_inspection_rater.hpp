// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo inspection inputs as supplied by the quoting front ends.
struct CargoInspectionInput {
    std::string inspection_no{};
    std::string cargo_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string currency_code{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string port_of_loading{};
    int quantity{};
    int container_count{};
};

/// CargoInspectionRater allocates cargo inspection when the vessel changes flag.
class CargoInspectionRater {
public:
    explicit CargoInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoInspectionInput& in) const;
    double rateLoadingForTerm(const CargoInspectionInput& in) const;
    double rateLoadingByAge(const CargoInspectionInput& in) const;
    double rateSurchargeByAge(const CargoInspectionInput& in) const;
    double rateSurchargeForTerm(const CargoInspectionInput& in) const;
    std::vector<std::string> validate(const CargoInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
