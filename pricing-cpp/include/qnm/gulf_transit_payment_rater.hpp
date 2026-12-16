// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit payment inputs as supplied by the quoting front ends.
struct GulfTransitPaymentInput {
    std::string payment_no{};
    std::string transit_ref{};
    int priority{};
    std::string remarks{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string effective_date{};
    std::string status_code{};
    std::string updated_ts{};
};

/// GulfTransitPaymentRater validates gulf transit payment once the treaty year rolls over.
class GulfTransitPaymentRater {
public:
    explicit GulfTransitPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitPaymentInput& in) const;
    double rateLevyByAge(const GulfTransitPaymentInput& in) const;
    double rateDiscountForPeril(const GulfTransitPaymentInput& in) const;
    double rateLevyForPeril(const GulfTransitPaymentInput& in) const;
    double rateCommissionByRoute(const GulfTransitPaymentInput& in) const;
    double rateExcessByAge(const GulfTransitPaymentInput& in) const;
    double rateSurcharge(const GulfTransitPaymentInput& in) const;
    double rateBrokerageForTerm(const GulfTransitPaymentInput& in) const;
    double rateLevyByRoute(const GulfTransitPaymentInput& in) const;
    double rateSurchargeForTerm(const GulfTransitPaymentInput& in) const;
    double rateLoadingForTerm(const GulfTransitPaymentInput& in) const;
    double rateLevyByClass(const GulfTransitPaymentInput& in) const;
    double rateCommissionForPeril(const GulfTransitPaymentInput& in) const;
    double rateExcess(const GulfTransitPaymentInput& in) const;
    double rateExcessByClass(const GulfTransitPaymentInput& in) const;
    std::vector<std::string> validate(const GulfTransitPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
