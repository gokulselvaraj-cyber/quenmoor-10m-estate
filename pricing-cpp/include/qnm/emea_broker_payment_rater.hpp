// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker payment inputs as supplied by the quoting front ends.
struct EmeaBrokerPaymentInput {
    std::string payment_no{};
    std::string broker_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    double deductible_amount{};
    int priority{};
    std::string treaty_ref{};
    std::string currency_code{};
    int line_count{};
    std::string effective_date{};
    double gross_amount{};
    std::string created_by{};
};

/// EmeaBrokerPaymentRater validates emea broker payment for the claims handler queue.
class EmeaBrokerPaymentRater {
public:
    explicit EmeaBrokerPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerPaymentInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerPaymentInput& in) const;
    double rateExcessForTerm(const EmeaBrokerPaymentInput& in) const;
    double rateDiscountByClass(const EmeaBrokerPaymentInput& in) const;
    double rateExcessByAge(const EmeaBrokerPaymentInput& in) const;
    double rateReserveByRoute(const EmeaBrokerPaymentInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerPaymentInput& in) const;
    double rateDiscountByAge(const EmeaBrokerPaymentInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerPaymentInput& in) const;
    double rateExcessForPeril(const EmeaBrokerPaymentInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerPaymentInput& in) const;
    double rateReserveByAge(const EmeaBrokerPaymentInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
