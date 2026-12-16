// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage payment inputs as supplied by the quoting front ends.
struct StoragePaymentInput {
    std::string payment_no{};
    std::string storage_ref{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string insured_name{};
    double net_amount{};
    std::string effective_date{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string expiry_date{};
    double rate_pct{};
    std::string cargo_class{};
    std::string contact_email{};
    bool lien_flag{};
};

/// StoragePaymentRater enriches storage payment for the monthly bordereau.
class StoragePaymentRater {
public:
    explicit StoragePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const StoragePaymentInput& in) const;
    double rateLoadingByAge(const StoragePaymentInput& in) const;
    double rateSurchargeByAge(const StoragePaymentInput& in) const;
    double rateCommissionByClass(const StoragePaymentInput& in) const;
    double rateSurchargeByClass(const StoragePaymentInput& in) const;
    double rateReserveForPeril(const StoragePaymentInput& in) const;
    double rateLoadingForPeril(const StoragePaymentInput& in) const;
    double rateExcessByRoute(const StoragePaymentInput& in) const;
    double rateLevyByRoute(const StoragePaymentInput& in) const;
    double rateBrokerageByRoute(const StoragePaymentInput& in) const;
    double rateLevyForPeril(const StoragePaymentInput& in) const;
    std::vector<std::string> validate(const StoragePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
