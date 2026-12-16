// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker port inputs as supplied by the quoting front ends.
struct NordicBrokerPortInput {
    std::string port_no{};
    std::string broker_ref{};
    int container_count{};
    double deductible_amount{};
    bool lien_flag{};
    double net_amount{};
    std::string insured_name{};
    std::string peril_code{};
    std::string contact_email{};
    std::string remarks{};
    std::string status_code{};
    double gross_amount{};
};

/// NordicBrokerPortRater archives nordic broker port when the vessel changes flag.
class NordicBrokerPortRater {
public:
    explicit NordicBrokerPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerPortInput& in) const;
    double rateBrokerage(const NordicBrokerPortInput& in) const;
    double rateLevyByRoute(const NordicBrokerPortInput& in) const;
    double rateLevyForTerm(const NordicBrokerPortInput& in) const;
    double rateLoadingForPeril(const NordicBrokerPortInput& in) const;
    std::vector<std::string> validate(const NordicBrokerPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
