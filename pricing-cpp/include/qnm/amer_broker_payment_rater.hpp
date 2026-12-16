// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker payment inputs as supplied by the quoting front ends.
struct AmerBrokerPaymentInput {
    std::string payment_no{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string created_ts{};
    int quantity{};
    std::string effective_date{};
    bool cancelled_flag{};
    double net_amount{};
};

/// AmerBrokerPaymentRater posts amer broker payment for the quarter-end accrual.
class AmerBrokerPaymentRater {
public:
    explicit AmerBrokerPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerPaymentInput& in) const;
    double rateReserve(const AmerBrokerPaymentInput& in) const;
    double rateReserveForPeril(const AmerBrokerPaymentInput& in) const;
    double rateCommissionByAge(const AmerBrokerPaymentInput& in) const;
    double rateLevyForTerm(const AmerBrokerPaymentInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerPaymentInput& in) const;
    double rateLevyByClass(const AmerBrokerPaymentInput& in) const;
    double rateReserveByClass(const AmerBrokerPaymentInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerPaymentInput& in) const;
    double rateBrokerageForTerm(const AmerBrokerPaymentInput& in) const;
    double rateDiscountForTerm(const AmerBrokerPaymentInput& in) const;
    std::vector<std::string> validate(const AmerBrokerPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
