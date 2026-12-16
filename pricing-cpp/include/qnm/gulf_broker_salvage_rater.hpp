// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker salvage inputs as supplied by the quoting front ends.
struct GulfBrokerSalvageInput {
    std::string salvage_no{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string status_code{};
    std::string contact_email{};
    std::string insured_name{};
    std::string vessel_name{};
    double deductible_amount{};
    double net_amount{};
    bool approved_flag{};
};

/// GulfBrokerSalvageRater validates gulf broker salvage when the vessel changes flag.
class GulfBrokerSalvageRater {
public:
    explicit GulfBrokerSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerSalvageInput& in) const;
    double rateSurchargeByRoute(const GulfBrokerSalvageInput& in) const;
    double rateBrokerageForPeril(const GulfBrokerSalvageInput& in) const;
    double rateSurchargeForPeril(const GulfBrokerSalvageInput& in) const;
    double rateSurchargeForTerm(const GulfBrokerSalvageInput& in) const;
    double rateLoadingByClass(const GulfBrokerSalvageInput& in) const;
    double rateBrokerageByRoute(const GulfBrokerSalvageInput& in) const;
    double rateReserve(const GulfBrokerSalvageInput& in) const;
    double rateLevyByAge(const GulfBrokerSalvageInput& in) const;
    std::vector<std::string> validate(const GulfBrokerSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
