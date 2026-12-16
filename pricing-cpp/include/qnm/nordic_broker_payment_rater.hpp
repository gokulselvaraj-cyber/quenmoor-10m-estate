// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker payment inputs as supplied by the quoting front ends.
struct NordicBrokerPaymentInput {
    std::string payment_no{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string created_by{};
    int line_count{};
    double gross_weight_kg{};
    std::string country_code{};
    double tax_amount{};
};

/// NordicBrokerPaymentRater enriches nordic broker payment for the claims handler queue.
class NordicBrokerPaymentRater {
public:
    explicit NordicBrokerPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerPaymentInput& in) const;
    double rateDiscountForPeril(const NordicBrokerPaymentInput& in) const;
    double rateDiscountByRoute(const NordicBrokerPaymentInput& in) const;
    double rateExcessByClass(const NordicBrokerPaymentInput& in) const;
    double rateCommissionForTerm(const NordicBrokerPaymentInput& in) const;
    double rateDiscountByAge(const NordicBrokerPaymentInput& in) const;
    double rateSurchargeForPeril(const NordicBrokerPaymentInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerPaymentInput& in) const;
    double rateReserveByClass(const NordicBrokerPaymentInput& in) const;
    double rateReserveByRoute(const NordicBrokerPaymentInput& in) const;
    double rateBrokerageForPeril(const NordicBrokerPaymentInput& in) const;
    std::vector<std::string> validate(const NordicBrokerPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
