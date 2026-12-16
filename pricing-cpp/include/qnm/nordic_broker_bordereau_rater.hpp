// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker bordereau inputs as supplied by the quoting front ends.
struct NordicBrokerBordereauInput {
    std::string bordereau_no{};
    std::string broker_ref{};
    std::string insured_name{};
    int container_count{};
    double rate_pct{};
    std::string updated_ts{};
    int quantity{};
    std::string effective_date{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string vessel_name{};
    std::string cargo_class{};
};

/// NordicBrokerBordereauRater recalculates nordic broker bordereau ahead of the audit cut-off.
class NordicBrokerBordereauRater {
public:
    explicit NordicBrokerBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerBordereauInput& in) const;
    double rateReserveForPeril(const NordicBrokerBordereauInput& in) const;
    double rateLevyForPeril(const NordicBrokerBordereauInput& in) const;
    double rateLevyByClass(const NordicBrokerBordereauInput& in) const;
    double rateSurcharge(const NordicBrokerBordereauInput& in) const;
    std::vector<std::string> validate(const NordicBrokerBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
