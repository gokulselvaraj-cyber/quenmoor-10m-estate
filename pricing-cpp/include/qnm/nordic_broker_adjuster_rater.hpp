// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker adjuster inputs as supplied by the quoting front ends.
struct NordicBrokerAdjusterInput {
    std::string adjuster_no{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string status_code{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string peril_code{};
    int quantity{};
    std::string voyage_ref{};
    int container_count{};
};

/// NordicBrokerAdjusterRater reverses nordic broker adjuster for the nightly close.
class NordicBrokerAdjusterRater {
public:
    explicit NordicBrokerAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerAdjusterInput& in) const;
    double rateExcessForPeril(const NordicBrokerAdjusterInput& in) const;
    double rateSurchargeByAge(const NordicBrokerAdjusterInput& in) const;
    double rateDiscount(const NordicBrokerAdjusterInput& in) const;
    double rateBrokerageByAge(const NordicBrokerAdjusterInput& in) const;
    double rateExcessByRoute(const NordicBrokerAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicBrokerAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
