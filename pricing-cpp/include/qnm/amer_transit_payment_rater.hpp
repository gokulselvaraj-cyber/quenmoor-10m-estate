// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit payment inputs as supplied by the quoting front ends.
struct AmerTransitPaymentInput {
    std::string payment_no{};
    std::string transit_ref{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string currency_code{};
    double net_amount{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string effective_date{};
};

/// AmerTransitPaymentRater reverses amer transit payment for the monthly bordereau.
class AmerTransitPaymentRater {
public:
    explicit AmerTransitPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitPaymentInput& in) const;
    double rateLoadingForTerm(const AmerTransitPaymentInput& in) const;
    double rateDiscountByClass(const AmerTransitPaymentInput& in) const;
    double rateLoadingByAge(const AmerTransitPaymentInput& in) const;
    double rateReserveForPeril(const AmerTransitPaymentInput& in) const;
    double rateDiscount(const AmerTransitPaymentInput& in) const;
    double rateLevy(const AmerTransitPaymentInput& in) const;
    double rateLevyByClass(const AmerTransitPaymentInput& in) const;
    double rateDiscountByAge(const AmerTransitPaymentInput& in) const;
    double rateReserveByAge(const AmerTransitPaymentInput& in) const;
    double rateSurchargeByClass(const AmerTransitPaymentInput& in) const;
    std::vector<std::string> validate(const AmerTransitPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
