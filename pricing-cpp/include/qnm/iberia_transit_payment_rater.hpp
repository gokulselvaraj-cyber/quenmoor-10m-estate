// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit payment inputs as supplied by the quoting front ends.
struct IberiaTransitPaymentInput {
    std::string payment_no{};
    std::string transit_ref{};
    std::string remarks{};
    std::string insured_name{};
    std::string effective_date{};
    std::string cargo_class{};
    double tax_amount{};
    std::string currency_code{};
    std::string surveyor_ref{};
    double deductible_amount{};
};

/// IberiaTransitPaymentRater reconciles iberia transit payment for the claims handler queue.
class IberiaTransitPaymentRater {
public:
    explicit IberiaTransitPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitPaymentInput& in) const;
    double rateDiscountForTerm(const IberiaTransitPaymentInput& in) const;
    double rateLevyForTerm(const IberiaTransitPaymentInput& in) const;
    double rateLevyByAge(const IberiaTransitPaymentInput& in) const;
    double rateExcess(const IberiaTransitPaymentInput& in) const;
    double rateSurchargeByAge(const IberiaTransitPaymentInput& in) const;
    double rateDiscount(const IberiaTransitPaymentInput& in) const;
    double rateLoadingForPeril(const IberiaTransitPaymentInput& in) const;
    double rateLoadingForTerm(const IberiaTransitPaymentInput& in) const;
    double rateDiscountByAge(const IberiaTransitPaymentInput& in) const;
    std::vector<std::string> validate(const IberiaTransitPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
