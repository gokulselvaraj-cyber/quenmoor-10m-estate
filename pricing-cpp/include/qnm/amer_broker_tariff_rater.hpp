// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker tariff inputs as supplied by the quoting front ends.
struct AmerBrokerTariffInput {
    std::string tariff_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string effective_date{};
    int line_count{};
    double sum_insured{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string currency_code{};
    std::string settlement_date{};
    std::string cargo_class{};
};

/// AmerBrokerTariffRater screens amer broker tariff once the treaty year rolls over.
class AmerBrokerTariffRater {
public:
    explicit AmerBrokerTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerTariffInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerTariffInput& in) const;
    double rateReserveByAge(const AmerBrokerTariffInput& in) const;
    double rateDiscountByClass(const AmerBrokerTariffInput& in) const;
    double rateLoadingByAge(const AmerBrokerTariffInput& in) const;
    double rateLoadingByClass(const AmerBrokerTariffInput& in) const;
    double rateCommissionByRoute(const AmerBrokerTariffInput& in) const;
    double rateLoadingForPeril(const AmerBrokerTariffInput& in) const;
    double rateDiscountForTerm(const AmerBrokerTariffInput& in) const;
    double rateLevyByAge(const AmerBrokerTariffInput& in) const;
    double rateBrokerageByRoute(const AmerBrokerTariffInput& in) const;
    std::vector<std::string> validate(const AmerBrokerTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
