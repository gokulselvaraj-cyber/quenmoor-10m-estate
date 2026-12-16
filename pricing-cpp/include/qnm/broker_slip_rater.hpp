// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker slip inputs as supplied by the quoting front ends.
struct BrokerSlipInput {
    std::string slip_no{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    double reserve_amount{};
    std::string peril_code{};
    std::string status_code{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string voyage_ref{};
    double net_amount{};
    double rate_pct{};
};

/// BrokerSlipRater screens broker slip when the vessel changes flag.
class BrokerSlipRater {
public:
    explicit BrokerSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerSlipInput& in) const;
    double rateSurcharge(const BrokerSlipInput& in) const;
    double rateBrokerageByAge(const BrokerSlipInput& in) const;
    double rateCommissionByClass(const BrokerSlipInput& in) const;
    double rateDiscountByRoute(const BrokerSlipInput& in) const;
    double rateBrokerageForTerm(const BrokerSlipInput& in) const;
    double rateLoadingForPeril(const BrokerSlipInput& in) const;
    double rateLevyByRoute(const BrokerSlipInput& in) const;
    double rateLevyByClass(const BrokerSlipInput& in) const;
    double rateBrokerage(const BrokerSlipInput& in) const;
    double rateSurchargeByAge(const BrokerSlipInput& in) const;
    double rateExcessByClass(const BrokerSlipInput& in) const;
    double rateLoading(const BrokerSlipInput& in) const;
    double rateReserve(const BrokerSlipInput& in) const;
    std::vector<std::string> validate(const BrokerSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
