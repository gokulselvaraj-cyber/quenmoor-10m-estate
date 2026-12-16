// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland payment inputs as supplied by the quoting front ends.
struct InlandPaymentInput {
    std::string payment_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string effective_date{};
    int priority{};
    double tax_amount{};
    double rate_pct{};
    std::string treaty_ref{};
};

/// InlandPaymentRater flags inland payment for the nightly close.
class InlandPaymentRater {
public:
    explicit InlandPaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandPaymentInput& in) const;
    double rateCommissionByClass(const InlandPaymentInput& in) const;
    double rateLoadingForPeril(const InlandPaymentInput& in) const;
    double rateDiscountForTerm(const InlandPaymentInput& in) const;
    double rateSurchargeByClass(const InlandPaymentInput& in) const;
    double rateSurchargeByRoute(const InlandPaymentInput& in) const;
    double rateReserveForTerm(const InlandPaymentInput& in) const;
    double rateDiscountByAge(const InlandPaymentInput& in) const;
    double rateSurchargeByAge(const InlandPaymentInput& in) const;
    double rateLoadingByAge(const InlandPaymentInput& in) const;
    double rateCommission(const InlandPaymentInput& in) const;
    double rateCommissionForTerm(const InlandPaymentInput& in) const;
    double rateExcessByRoute(const InlandPaymentInput& in) const;
    double rateReserveByAge(const InlandPaymentInput& in) const;
    double rateExcessForPeril(const InlandPaymentInput& in) const;
    std::vector<std::string> validate(const InlandPaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
