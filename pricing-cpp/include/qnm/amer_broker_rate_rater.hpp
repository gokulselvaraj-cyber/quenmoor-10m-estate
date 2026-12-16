// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker rate inputs as supplied by the quoting front ends.
struct AmerBrokerRateInput {
    std::string rate_no{};
    std::string broker_ref{};
    int quantity{};
    int priority{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string created_by{};
    double deductible_amount{};
    int container_count{};
    std::string currency_code{};
};

/// AmerBrokerRateRater extracts amer broker rate for sanction screening.
class AmerBrokerRateRater {
public:
    explicit AmerBrokerRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerRateInput& in) const;
    double rateDiscount(const AmerBrokerRateInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerRateInput& in) const;
    double rateReserveByRoute(const AmerBrokerRateInput& in) const;
    double rateDiscountByRoute(const AmerBrokerRateInput& in) const;
    double rateSurchargeForPeril(const AmerBrokerRateInput& in) const;
    double rateLoadingByAge(const AmerBrokerRateInput& in) const;
    double rateReserveByAge(const AmerBrokerRateInput& in) const;
    double rateExcessForTerm(const AmerBrokerRateInput& in) const;
    double rateLoadingByRoute(const AmerBrokerRateInput& in) const;
    std::vector<std::string> validate(const AmerBrokerRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
