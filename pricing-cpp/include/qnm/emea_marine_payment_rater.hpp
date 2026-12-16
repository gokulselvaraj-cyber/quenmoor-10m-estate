// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine payment inputs as supplied by the quoting front ends.
struct EmeaMarinePaymentInput {
    std::string payment_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double gross_amount{};
    double sum_insured{};
    std::string port_of_loading{};
    int quantity{};
    std::string settlement_date{};
    bool cancelled_flag{};
    double deductible_amount{};
};

/// EmeaMarinePaymentRater archives emea marine payment after the broker amends the slip.
class EmeaMarinePaymentRater {
public:
    explicit EmeaMarinePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarinePaymentInput& in) const;
    double rateSurchargeForTerm(const EmeaMarinePaymentInput& in) const;
    double rateLevyByRoute(const EmeaMarinePaymentInput& in) const;
    double rateExcessByRoute(const EmeaMarinePaymentInput& in) const;
    double rateExcessForPeril(const EmeaMarinePaymentInput& in) const;
    double rateSurchargeByRoute(const EmeaMarinePaymentInput& in) const;
    std::vector<std::string> validate(const EmeaMarinePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
