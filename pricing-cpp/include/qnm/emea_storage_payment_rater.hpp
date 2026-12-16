// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage payment inputs as supplied by the quoting front ends.
struct EmeaStoragePaymentInput {
    std::string payment_no{};
    std::string storage_ref{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string insured_name{};
    int priority{};
    std::string port_of_loading{};
    int line_count{};
    std::string currency_code{};
    std::string effective_date{};
    double gross_amount{};
    double sum_insured{};
    std::string expiry_date{};
};

/// EmeaStoragePaymentRater reconciles emea storage payment after the broker amends the slip.
class EmeaStoragePaymentRater {
public:
    explicit EmeaStoragePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStoragePaymentInput& in) const;
    double rateLoadingForTerm(const EmeaStoragePaymentInput& in) const;
    double rateLoadingByAge(const EmeaStoragePaymentInput& in) const;
    double rateBrokerageForTerm(const EmeaStoragePaymentInput& in) const;
    double rateDiscountByClass(const EmeaStoragePaymentInput& in) const;
    double rateLoadingByRoute(const EmeaStoragePaymentInput& in) const;
    double rateLoading(const EmeaStoragePaymentInput& in) const;
    double rateLevy(const EmeaStoragePaymentInput& in) const;
    double rateCommissionByRoute(const EmeaStoragePaymentInput& in) const;
    double rateReserveForPeril(const EmeaStoragePaymentInput& in) const;
    double rateCommission(const EmeaStoragePaymentInput& in) const;
    double rateBrokerage(const EmeaStoragePaymentInput& in) const;
    double rateDiscountByAge(const EmeaStoragePaymentInput& in) const;
    std::vector<std::string> validate(const EmeaStoragePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
