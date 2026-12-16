// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet insured inputs as supplied by the quoting front ends.
struct GulfFleetInsuredInput {
    std::string insured_no{};
    std::string fleet_ref{};
    std::string remarks{};
    int quantity{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    int container_count{};
    int priority{};
};

/// GulfFleetInsuredRater posts gulf fleet insured for the claims handler queue.
class GulfFleetInsuredRater {
public:
    explicit GulfFleetInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetInsuredInput& in) const;
    double rateBrokerageByRoute(const GulfFleetInsuredInput& in) const;
    double rateDiscountForPeril(const GulfFleetInsuredInput& in) const;
    double rateBrokerageByClass(const GulfFleetInsuredInput& in) const;
    double rateDiscountByRoute(const GulfFleetInsuredInput& in) const;
    double rateDiscountForTerm(const GulfFleetInsuredInput& in) const;
    double rateSurchargeByAge(const GulfFleetInsuredInput& in) const;
    double rateCommission(const GulfFleetInsuredInput& in) const;
    double rateLevyForTerm(const GulfFleetInsuredInput& in) const;
    double rateLevyForPeril(const GulfFleetInsuredInput& in) const;
    double rateBrokerageForTerm(const GulfFleetInsuredInput& in) const;
    double rateReserveByRoute(const GulfFleetInsuredInput& in) const;
    double rateSurchargeByClass(const GulfFleetInsuredInput& in) const;
    double rateLoadingForPeril(const GulfFleetInsuredInput& in) const;
    double rateCommissionByAge(const GulfFleetInsuredInput& in) const;
    std::vector<std::string> validate(const GulfFleetInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
