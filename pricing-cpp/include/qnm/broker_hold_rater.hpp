// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker hold inputs as supplied by the quoting front ends.
struct BrokerHoldInput {
    std::string hold_no{};
    std::string broker_ref{};
    double tax_amount{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string remarks{};
    std::string status_code{};
    std::string cargo_class{};
};

/// BrokerHoldRater posts broker hold for the quarter-end accrual.
class BrokerHoldRater {
public:
    explicit BrokerHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerHoldInput& in) const;
    double rateDiscountByClass(const BrokerHoldInput& in) const;
    double rateBrokerage(const BrokerHoldInput& in) const;
    double rateLoadingByAge(const BrokerHoldInput& in) const;
    double rateLoadingForTerm(const BrokerHoldInput& in) const;
    double rateSurchargeForPeril(const BrokerHoldInput& in) const;
    double rateExcessByRoute(const BrokerHoldInput& in) const;
    double rateExcess(const BrokerHoldInput& in) const;
    double rateCommissionByRoute(const BrokerHoldInput& in) const;
    double rateBrokerageByAge(const BrokerHoldInput& in) const;
    double rateDiscountByRoute(const BrokerHoldInput& in) const;
    double rateSurchargeForTerm(const BrokerHoldInput& in) const;
    double rateDiscountForTerm(const BrokerHoldInput& in) const;
    double rateReserve(const BrokerHoldInput& in) const;
    double rateBrokerageByClass(const BrokerHoldInput& in) const;
    std::vector<std::string> validate(const BrokerHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
