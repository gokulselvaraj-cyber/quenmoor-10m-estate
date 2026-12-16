// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker accumulation inputs as supplied by the quoting front ends.
struct NordicBrokerAccumulationInput {
    std::string accumulation_no{};
    std::string broker_ref{};
    std::string created_by{};
    int line_count{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string created_ts{};
    bool approved_flag{};
    std::string cargo_class{};
    double net_amount{};
    std::string vessel_name{};
};

/// NordicBrokerAccumulationRater flags nordic broker accumulation once the treaty year rolls over.
class NordicBrokerAccumulationRater {
public:
    explicit NordicBrokerAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerAccumulationInput& in) const;
    double rateDiscountByClass(const NordicBrokerAccumulationInput& in) const;
    double rateCommissionForTerm(const NordicBrokerAccumulationInput& in) const;
    double rateExcessByAge(const NordicBrokerAccumulationInput& in) const;
    double rateReserveForPeril(const NordicBrokerAccumulationInput& in) const;
    double rateLoadingByAge(const NordicBrokerAccumulationInput& in) const;
    double rateDiscountByRoute(const NordicBrokerAccumulationInput& in) const;
    double rateDiscountByAge(const NordicBrokerAccumulationInput& in) const;
    double rateSurchargeByRoute(const NordicBrokerAccumulationInput& in) const;
    double rateCommissionForPeril(const NordicBrokerAccumulationInput& in) const;
    double rateDiscount(const NordicBrokerAccumulationInput& in) const;
    double rateLevyByAge(const NordicBrokerAccumulationInput& in) const;
    double rateExcess(const NordicBrokerAccumulationInput& in) const;
    double rateReserveByAge(const NordicBrokerAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicBrokerAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
