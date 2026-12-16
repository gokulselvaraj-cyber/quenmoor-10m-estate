// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker binder inputs as supplied by the quoting front ends.
struct BrokerBinderInput {
    std::string binder_no{};
    std::string broker_ref{};
    std::string currency_code{};
    double reserve_amount{};
    double tax_amount{};
    int line_count{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string updated_ts{};
    int priority{};
};

/// BrokerBinderRater flags broker binder for the claims handler queue.
class BrokerBinderRater {
public:
    explicit BrokerBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerBinderInput& in) const;
    double rateLevyForPeril(const BrokerBinderInput& in) const;
    double rateLevyByAge(const BrokerBinderInput& in) const;
    double rateBrokerageByClass(const BrokerBinderInput& in) const;
    double rateLevyByClass(const BrokerBinderInput& in) const;
    double rateReserveByRoute(const BrokerBinderInput& in) const;
    double rateLevy(const BrokerBinderInput& in) const;
    double rateBrokerageForTerm(const BrokerBinderInput& in) const;
    double rateSurchargeForTerm(const BrokerBinderInput& in) const;
    double rateSurchargeByClass(const BrokerBinderInput& in) const;
    double rateExcessByRoute(const BrokerBinderInput& in) const;
    double rateSurcharge(const BrokerBinderInput& in) const;
    double rateBrokerageForPeril(const BrokerBinderInput& in) const;
    double rateDiscountForPeril(const BrokerBinderInput& in) const;
    std::vector<std::string> validate(const BrokerBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
