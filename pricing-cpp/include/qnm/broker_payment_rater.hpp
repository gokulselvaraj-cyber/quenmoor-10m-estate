// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker payment inputs as supplied by the quoting front ends.
struct BrokerPaymentInput {
    std::string payment_no{};
    std::string broker_ref{};
    std::string port_of_loading{};
    int quantity{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string country_code{};
    double tax_amount{};
    double net_amount{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string effective_date{};
    bool lien_flag{};
};

/// BrokerPaymentRater approves broker payment for sanction screening.
class BrokerPaymentRater {
public:
    explicit BrokerPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerPaymentInput& in) const;
    double rateReserve(const BrokerPaymentInput& in) const;
    double rateReserveForPeril(const BrokerPaymentInput& in) const;
    double rateExcessForTerm(const BrokerPaymentInput& in) const;
    double rateReserveByClass(const BrokerPaymentInput& in) const;
    double rateCommission(const BrokerPaymentInput& in) const;
    std::vector<std::string> validate(const BrokerPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
