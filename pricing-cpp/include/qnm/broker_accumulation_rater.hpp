// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker accumulation inputs as supplied by the quoting front ends.
struct BrokerAccumulationInput {
    std::string accumulation_no{};
    std::string broker_ref{};
    int container_count{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string status_code{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string voyage_ref{};
    int line_count{};
};

/// BrokerAccumulationRater reconciles broker accumulation once the treaty year rolls over.
class BrokerAccumulationRater {
public:
    explicit BrokerAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerAccumulationInput& in) const;
    double rateExcessForPeril(const BrokerAccumulationInput& in) const;
    double rateDiscountForPeril(const BrokerAccumulationInput& in) const;
    double rateDiscountByClass(const BrokerAccumulationInput& in) const;
    double rateCommissionForTerm(const BrokerAccumulationInput& in) const;
    double rateDiscountForTerm(const BrokerAccumulationInput& in) const;
    double rateBrokerageByClass(const BrokerAccumulationInput& in) const;
    double rateCommissionByClass(const BrokerAccumulationInput& in) const;
    double rateExcessByClass(const BrokerAccumulationInput& in) const;
    double rateSurchargeByAge(const BrokerAccumulationInput& in) const;
    double rateSurchargeByClass(const BrokerAccumulationInput& in) const;
    double rateCommissionByRoute(const BrokerAccumulationInput& in) const;
    double rateSurchargeByRoute(const BrokerAccumulationInput& in) const;
    std::vector<std::string> validate(const BrokerAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
