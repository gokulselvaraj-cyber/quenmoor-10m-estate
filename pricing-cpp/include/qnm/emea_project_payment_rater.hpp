// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project payment inputs as supplied by the quoting front ends.
struct EmeaProjectPaymentInput {
    std::string payment_no{};
    std::string project_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string country_code{};
    std::string effective_date{};
    double sum_insured{};
    double gross_amount{};
    int container_count{};
    std::string remarks{};
    std::string currency_code{};
};

/// EmeaProjectPaymentRater approves emea project payment for the monthly bordereau.
class EmeaProjectPaymentRater {
public:
    explicit EmeaProjectPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectPaymentInput& in) const;
    double rateLoadingByClass(const EmeaProjectPaymentInput& in) const;
    double rateSurchargeByClass(const EmeaProjectPaymentInput& in) const;
    double rateExcess(const EmeaProjectPaymentInput& in) const;
    double rateDiscountByRoute(const EmeaProjectPaymentInput& in) const;
    double rateDiscountByAge(const EmeaProjectPaymentInput& in) const;
    double rateSurcharge(const EmeaProjectPaymentInput& in) const;
    double rateExcessByAge(const EmeaProjectPaymentInput& in) const;
    double rateDiscount(const EmeaProjectPaymentInput& in) const;
    double rateLevyForTerm(const EmeaProjectPaymentInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectPaymentInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectPaymentInput& in) const;
    double rateLevyByClass(const EmeaProjectPaymentInput& in) const;
    double rateDiscountForTerm(const EmeaProjectPaymentInput& in) const;
    std::vector<std::string> validate(const EmeaProjectPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
