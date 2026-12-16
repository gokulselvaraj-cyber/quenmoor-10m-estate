// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker cession inputs as supplied by the quoting front ends.
struct AmerBrokerCessionInput {
    std::string cession_no{};
    std::string broker_ref{};
    int line_count{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string created_by{};
    int quantity{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
};

/// AmerBrokerCessionRater archives amer broker cession when the vessel changes flag.
class AmerBrokerCessionRater {
public:
    explicit AmerBrokerCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerCessionInput& in) const;
    double rateLevyForPeril(const AmerBrokerCessionInput& in) const;
    double rateReserveByAge(const AmerBrokerCessionInput& in) const;
    double rateCommissionByClass(const AmerBrokerCessionInput& in) const;
    double rateDiscountForPeril(const AmerBrokerCessionInput& in) const;
    double rateExcess(const AmerBrokerCessionInput& in) const;
    double rateCommissionForPeril(const AmerBrokerCessionInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerCessionInput& in) const;
    double rateReserveForPeril(const AmerBrokerCessionInput& in) const;
    double rateSurcharge(const AmerBrokerCessionInput& in) const;
    std::vector<std::string> validate(const AmerBrokerCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
