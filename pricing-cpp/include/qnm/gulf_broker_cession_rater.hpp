// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker cession inputs as supplied by the quoting front ends.
struct GulfBrokerCessionInput {
    std::string cession_no{};
    std::string broker_ref{};
    int quantity{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string peril_code{};
    std::string country_code{};
    double rate_pct{};
    int line_count{};
    std::string expiry_date{};
    double tax_amount{};
    std::string created_ts{};
    std::string insured_name{};
};

/// GulfBrokerCessionRater reports on gulf broker cession for sanction screening.
class GulfBrokerCessionRater {
public:
    explicit GulfBrokerCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerCessionInput& in) const;
    double rateLoadingByClass(const GulfBrokerCessionInput& in) const;
    double rateLoadingForPeril(const GulfBrokerCessionInput& in) const;
    double rateDiscountByClass(const GulfBrokerCessionInput& in) const;
    double rateCommission(const GulfBrokerCessionInput& in) const;
    double rateLoadingByRoute(const GulfBrokerCessionInput& in) const;
    double rateSurchargeByClass(const GulfBrokerCessionInput& in) const;
    double rateLevyByClass(const GulfBrokerCessionInput& in) const;
    double rateReserveForPeril(const GulfBrokerCessionInput& in) const;
    double rateLevy(const GulfBrokerCessionInput& in) const;
    double rateExcessByAge(const GulfBrokerCessionInput& in) const;
    std::vector<std::string> validate(const GulfBrokerCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
