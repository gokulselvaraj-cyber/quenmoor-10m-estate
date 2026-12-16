// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker payment inputs as supplied by the quoting front ends.
struct GulfBrokerPaymentInput {
    std::string payment_no{};
    std::string broker_ref{};
    std::string remarks{};
    std::string treaty_ref{};
    double net_amount{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string voyage_ref{};
    double deductible_amount{};
    int line_count{};
    double tax_amount{};
    std::string port_of_discharge{};
};

/// GulfBrokerPaymentRater allocates gulf broker payment ahead of the audit cut-off.
class GulfBrokerPaymentRater {
public:
    explicit GulfBrokerPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerPaymentInput& in) const;
    double rateLoadingByRoute(const GulfBrokerPaymentInput& in) const;
    double rateDiscountByClass(const GulfBrokerPaymentInput& in) const;
    double rateSurchargeForPeril(const GulfBrokerPaymentInput& in) const;
    double rateReserve(const GulfBrokerPaymentInput& in) const;
    double rateReserveByClass(const GulfBrokerPaymentInput& in) const;
    double rateLoadingByAge(const GulfBrokerPaymentInput& in) const;
    double rateDiscountForTerm(const GulfBrokerPaymentInput& in) const;
    double rateCommissionByClass(const GulfBrokerPaymentInput& in) const;
    double rateDiscountForPeril(const GulfBrokerPaymentInput& in) const;
    double rateBrokerage(const GulfBrokerPaymentInput& in) const;
    double rateReserveForPeril(const GulfBrokerPaymentInput& in) const;
    double rateSurchargeForTerm(const GulfBrokerPaymentInput& in) const;
    double rateDiscount(const GulfBrokerPaymentInput& in) const;
    std::vector<std::string> validate(const GulfBrokerPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
