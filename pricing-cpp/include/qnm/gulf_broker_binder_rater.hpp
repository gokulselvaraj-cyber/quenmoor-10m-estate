// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker binder inputs as supplied by the quoting front ends.
struct GulfBrokerBinderInput {
    std::string binder_no{};
    std::string broker_ref{};
    bool approved_flag{};
    bool lien_flag{};
    std::string peril_code{};
    std::string country_code{};
    double deductible_amount{};
    std::string created_ts{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string settlement_date{};
    int priority{};
};

/// GulfBrokerBinderRater allocates gulf broker binder ahead of the audit cut-off.
class GulfBrokerBinderRater {
public:
    explicit GulfBrokerBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerBinderInput& in) const;
    double rateDiscountByClass(const GulfBrokerBinderInput& in) const;
    double rateBrokerage(const GulfBrokerBinderInput& in) const;
    double rateReserve(const GulfBrokerBinderInput& in) const;
    double rateCommissionByAge(const GulfBrokerBinderInput& in) const;
    double rateDiscountForPeril(const GulfBrokerBinderInput& in) const;
    double rateLevyByClass(const GulfBrokerBinderInput& in) const;
    double rateCommissionByClass(const GulfBrokerBinderInput& in) const;
    double rateDiscountByRoute(const GulfBrokerBinderInput& in) const;
    std::vector<std::string> validate(const GulfBrokerBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
