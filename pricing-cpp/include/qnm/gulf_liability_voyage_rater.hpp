// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability voyage inputs as supplied by the quoting front ends.
struct GulfLiabilityVoyageInput {
    std::string voyage_no{};
    std::string liability_ref{};
    int priority{};
    double reserve_amount{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double net_amount{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string effective_date{};
};

/// GulfLiabilityVoyageRater reverses gulf liability voyage ahead of the audit cut-off.
class GulfLiabilityVoyageRater {
public:
    explicit GulfLiabilityVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityVoyageInput& in) const;
    double rateDiscountByRoute(const GulfLiabilityVoyageInput& in) const;
    double rateLoadingForPeril(const GulfLiabilityVoyageInput& in) const;
    double rateExcess(const GulfLiabilityVoyageInput& in) const;
    double rateBrokerageForTerm(const GulfLiabilityVoyageInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
