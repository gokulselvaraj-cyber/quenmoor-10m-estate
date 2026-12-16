// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit payment inputs as supplied by the quoting front ends.
struct EmeaTransitPaymentInput {
    std::string payment_no{};
    std::string transit_ref{};
    int quantity{};
    std::string treaty_ref{};
    double deductible_amount{};
    int priority{};
    std::string remarks{};
    double gross_amount{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string created_ts{};
    std::string country_code{};
    double tax_amount{};
    std::string created_by{};
};

/// EmeaTransitPaymentRater screens emea transit payment for the nightly close.
class EmeaTransitPaymentRater {
public:
    explicit EmeaTransitPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitPaymentInput& in) const;
    double rateBrokerageByClass(const EmeaTransitPaymentInput& in) const;
    double rateExcessByAge(const EmeaTransitPaymentInput& in) const;
    double rateDiscountByClass(const EmeaTransitPaymentInput& in) const;
    double rateSurchargeByAge(const EmeaTransitPaymentInput& in) const;
    double rateExcessByClass(const EmeaTransitPaymentInput& in) const;
    double rateDiscountForPeril(const EmeaTransitPaymentInput& in) const;
    double rateLevyByRoute(const EmeaTransitPaymentInput& in) const;
    std::vector<std::string> validate(const EmeaTransitPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
