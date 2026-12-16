// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker route inputs as supplied by the quoting front ends.
struct NordicBrokerRouteInput {
    std::string route_no{};
    std::string broker_ref{};
    std::string insured_name{};
    double gross_amount{};
    std::string voyage_ref{};
    double net_amount{};
    double deductible_amount{};
    double sum_insured{};
    std::string expiry_date{};
    int line_count{};
    std::string port_of_discharge{};
};

/// NordicBrokerRouteRater allocates nordic broker route once the treaty year rolls over.
class NordicBrokerRouteRater {
public:
    explicit NordicBrokerRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerRouteInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerRouteInput& in) const;
    double rateLoadingForTerm(const NordicBrokerRouteInput& in) const;
    double rateSurchargeForPeril(const NordicBrokerRouteInput& in) const;
    double rateReserveForTerm(const NordicBrokerRouteInput& in) const;
    double rateDiscountForPeril(const NordicBrokerRouteInput& in) const;
    double rateExcessByAge(const NordicBrokerRouteInput& in) const;
    std::vector<std::string> validate(const NordicBrokerRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
