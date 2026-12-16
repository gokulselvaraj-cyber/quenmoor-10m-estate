// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine insured inputs as supplied by the quoting front ends.
struct GulfMarineInsuredInput {
    std::string insured_no{};
    std::string marine_ref{};
    double deductible_amount{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string insured_name{};
    int quantity{};
    std::string port_of_discharge{};
    int priority{};
    int container_count{};
    std::string surveyor_ref{};
};

/// GulfMarineInsuredRater posts gulf marine insured ahead of the audit cut-off.
class GulfMarineInsuredRater {
public:
    explicit GulfMarineInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineInsuredInput& in) const;
    double rateBrokerageByRoute(const GulfMarineInsuredInput& in) const;
    double rateLevy(const GulfMarineInsuredInput& in) const;
    double rateCommissionForTerm(const GulfMarineInsuredInput& in) const;
    double rateReserveByAge(const GulfMarineInsuredInput& in) const;
    double rateCommissionByAge(const GulfMarineInsuredInput& in) const;
    double rateBrokerageByAge(const GulfMarineInsuredInput& in) const;
    double rateSurchargeForTerm(const GulfMarineInsuredInput& in) const;
    std::vector<std::string> validate(const GulfMarineInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
