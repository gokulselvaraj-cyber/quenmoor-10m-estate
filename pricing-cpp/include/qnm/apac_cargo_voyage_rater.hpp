// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo voyage inputs as supplied by the quoting front ends.
struct ApacCargoVoyageInput {
    std::string voyage_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string cargo_class{};
};

/// ApacCargoVoyageRater posts apac cargo voyage ahead of the audit cut-off.
class ApacCargoVoyageRater {
public:
    explicit ApacCargoVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoVoyageInput& in) const;
    double rateBrokerageForPeril(const ApacCargoVoyageInput& in) const;
    double rateDiscountByRoute(const ApacCargoVoyageInput& in) const;
    double rateReserveByRoute(const ApacCargoVoyageInput& in) const;
    double rateReserveForPeril(const ApacCargoVoyageInput& in) const;
    double rateReserveForTerm(const ApacCargoVoyageInput& in) const;
    std::vector<std::string> validate(const ApacCargoVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
