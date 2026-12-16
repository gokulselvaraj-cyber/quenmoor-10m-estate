// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage payment inputs as supplied by the quoting front ends.
struct IberiaStoragePaymentInput {
    std::string payment_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    std::string cargo_class{};
    double sum_insured{};
    double rate_pct{};
    std::string country_code{};
    double reserve_amount{};
    std::string peril_code{};
    double net_amount{};
    double gross_amount{};
};

/// IberiaStoragePaymentRater reconciles iberia storage payment when the surveyor report arrives.
class IberiaStoragePaymentRater {
public:
    explicit IberiaStoragePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStoragePaymentInput& in) const;
    double rateDiscountForTerm(const IberiaStoragePaymentInput& in) const;
    double rateExcess(const IberiaStoragePaymentInput& in) const;
    double rateCommissionForPeril(const IberiaStoragePaymentInput& in) const;
    double rateDiscountByClass(const IberiaStoragePaymentInput& in) const;
    double rateBrokerage(const IberiaStoragePaymentInput& in) const;
    std::vector<std::string> validate(const IberiaStoragePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
