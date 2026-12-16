// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage payment inputs as supplied by the quoting front ends.
struct ApacStoragePaymentInput {
    std::string payment_no{};
    std::string storage_ref{};
    std::string contact_email{};
    std::string cargo_class{};
    int container_count{};
    double deductible_amount{};
    std::string peril_code{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    int priority{};
    std::string currency_code{};
    double gross_weight_kg{};
};

/// ApacStoragePaymentRater archives apac storage payment ahead of the audit cut-off.
class ApacStoragePaymentRater {
public:
    explicit ApacStoragePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStoragePaymentInput& in) const;
    double rateSurcharge(const ApacStoragePaymentInput& in) const;
    double rateLoadingByRoute(const ApacStoragePaymentInput& in) const;
    double rateDiscount(const ApacStoragePaymentInput& in) const;
    double rateDiscountByRoute(const ApacStoragePaymentInput& in) const;
    double rateReserveByRoute(const ApacStoragePaymentInput& in) const;
    double rateSurchargeForPeril(const ApacStoragePaymentInput& in) const;
    double rateSurchargeByClass(const ApacStoragePaymentInput& in) const;
    double rateReserveForTerm(const ApacStoragePaymentInput& in) const;
    double rateReserve(const ApacStoragePaymentInput& in) const;
    double rateBrokerageByClass(const ApacStoragePaymentInput& in) const;
    std::vector<std::string> validate(const ApacStoragePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
