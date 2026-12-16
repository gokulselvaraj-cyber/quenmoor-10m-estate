// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker container inputs as supplied by the quoting front ends.
struct NordicBrokerContainerInput {
    std::string container_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    bool approved_flag{};
    int quantity{};
    std::string treaty_ref{};
    std::string vessel_name{};
    double net_amount{};
    int priority{};
    std::string port_of_loading{};
};

/// NordicBrokerContainerRater enriches nordic broker container once the treaty year rolls over.
class NordicBrokerContainerRater {
public:
    explicit NordicBrokerContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerContainerInput& in) const;
    double rateLevyByClass(const NordicBrokerContainerInput& in) const;
    double rateCommissionByRoute(const NordicBrokerContainerInput& in) const;
    double rateCommissionForTerm(const NordicBrokerContainerInput& in) const;
    double rateBrokerage(const NordicBrokerContainerInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerContainerInput& in) const;
    double rateExcessByClass(const NordicBrokerContainerInput& in) const;
    double rateCommissionByClass(const NordicBrokerContainerInput& in) const;
    double rateLevy(const NordicBrokerContainerInput& in) const;
    double rateLoadingForTerm(const NordicBrokerContainerInput& in) const;
    std::vector<std::string> validate(const NordicBrokerContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
