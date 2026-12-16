// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker cession inputs as supplied by the quoting front ends.
struct IberiaBrokerCessionInput {
    std::string cession_no{};
    std::string broker_ref{};
    double gross_amount{};
    int quantity{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    double net_amount{};
    int line_count{};
    bool lien_flag{};
};

/// IberiaBrokerCessionRater validates iberia broker cession after the broker amends the slip.
class IberiaBrokerCessionRater {
public:
    explicit IberiaBrokerCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerCessionInput& in) const;
    double rateExcessByClass(const IberiaBrokerCessionInput& in) const;
    double rateLevyForTerm(const IberiaBrokerCessionInput& in) const;
    double rateLevyByRoute(const IberiaBrokerCessionInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerCessionInput& in) const;
    double rateReserveForPeril(const IberiaBrokerCessionInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerCessionInput& in) const;
    double rateDiscountForTerm(const IberiaBrokerCessionInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerCessionInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerCessionInput& in) const;
    double rateLevy(const IberiaBrokerCessionInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerCessionInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
