// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker adjuster inputs as supplied by the quoting front ends.
struct GulfBrokerAdjusterInput {
    std::string adjuster_no{};
    std::string broker_ref{};
    int container_count{};
    std::string insured_name{};
    std::string created_ts{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    bool lien_flag{};
    double sum_insured{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    std::string expiry_date{};
};

/// GulfBrokerAdjusterRater reverses gulf broker adjuster after the broker amends the slip.
class GulfBrokerAdjusterRater {
public:
    explicit GulfBrokerAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerAdjusterInput& in) const;
    double rateCommissionForPeril(const GulfBrokerAdjusterInput& in) const;
    double rateExcessByAge(const GulfBrokerAdjusterInput& in) const;
    double rateSurchargeByAge(const GulfBrokerAdjusterInput& in) const;
    double rateLevyByClass(const GulfBrokerAdjusterInput& in) const;
    double rateReserveForTerm(const GulfBrokerAdjusterInput& in) const;
    double rateDiscountByAge(const GulfBrokerAdjusterInput& in) const;
    double rateExcessByRoute(const GulfBrokerAdjusterInput& in) const;
    double rateExcessByClass(const GulfBrokerAdjusterInput& in) const;
    double rateCommissionByRoute(const GulfBrokerAdjusterInput& in) const;
    double rateBrokerageByAge(const GulfBrokerAdjusterInput& in) const;
    std::vector<std::string> validate(const GulfBrokerAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
