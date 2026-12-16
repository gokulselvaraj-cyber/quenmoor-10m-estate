// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet container inputs as supplied by the quoting front ends.
struct IberiaFleetContainerInput {
    std::string container_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    std::string insured_name{};
    std::string port_of_loading{};
    int container_count{};
    double rate_pct{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string broker_ref{};
    std::string settlement_date{};
};

/// IberiaFleetContainerRater extracts iberia fleet container for the monthly bordereau.
class IberiaFleetContainerRater {
public:
    explicit IberiaFleetContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetContainerInput& in) const;
    double rateDiscount(const IberiaFleetContainerInput& in) const;
    double rateCommissionByRoute(const IberiaFleetContainerInput& in) const;
    double rateExcess(const IberiaFleetContainerInput& in) const;
    double rateLevy(const IberiaFleetContainerInput& in) const;
    double rateCommissionByClass(const IberiaFleetContainerInput& in) const;
    double rateBrokerageByAge(const IberiaFleetContainerInput& in) const;
    std::vector<std::string> validate(const IberiaFleetContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
