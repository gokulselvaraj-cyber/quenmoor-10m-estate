// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit payment inputs as supplied by the quoting front ends.
struct ApacTransitPaymentInput {
    std::string payment_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string currency_code{};
    int container_count{};
    double gross_amount{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string remarks{};
};

/// ApacTransitPaymentRater approves apac transit payment for the monthly bordereau.
class ApacTransitPaymentRater {
public:
    explicit ApacTransitPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitPaymentInput& in) const;
    double rateExcess(const ApacTransitPaymentInput& in) const;
    double rateExcessByRoute(const ApacTransitPaymentInput& in) const;
    double rateReserveForPeril(const ApacTransitPaymentInput& in) const;
    double rateDiscountByRoute(const ApacTransitPaymentInput& in) const;
    double rateCommissionByAge(const ApacTransitPaymentInput& in) const;
    double rateLoadingByAge(const ApacTransitPaymentInput& in) const;
    double rateDiscountForTerm(const ApacTransitPaymentInput& in) const;
    double rateBrokerage(const ApacTransitPaymentInput& in) const;
    double rateDiscount(const ApacTransitPaymentInput& in) const;
    std::vector<std::string> validate(const ApacTransitPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
