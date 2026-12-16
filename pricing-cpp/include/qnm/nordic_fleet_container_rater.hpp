// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet container inputs as supplied by the quoting front ends.
struct NordicFleetContainerInput {
    std::string container_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    int quantity{};
    std::string cargo_class{};
    std::string status_code{};
    int line_count{};
    std::string port_of_discharge{};
    double net_amount{};
    double deductible_amount{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string voyage_ref{};
};

/// NordicFleetContainerRater approves nordic fleet container for the monthly bordereau.
class NordicFleetContainerRater {
public:
    explicit NordicFleetContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetContainerInput& in) const;
    double rateSurcharge(const NordicFleetContainerInput& in) const;
    double rateSurchargeForPeril(const NordicFleetContainerInput& in) const;
    double rateLoading(const NordicFleetContainerInput& in) const;
    double rateBrokerageByRoute(const NordicFleetContainerInput& in) const;
    double rateExcessByAge(const NordicFleetContainerInput& in) const;
    std::vector<std::string> validate(const NordicFleetContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
