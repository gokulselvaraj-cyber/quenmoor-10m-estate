// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage cancellation inputs as supplied by the quoting front ends.
struct StorageCancellationInput {
    std::string cancellation_no{};
    std::string storage_ref{};
    int priority{};
    double tax_amount{};
    std::string vessel_name{};
    std::string currency_code{};
    double gross_amount{};
    double gross_weight_kg{};
    int quantity{};
    std::string peril_code{};
    std::string contact_email{};
    std::string created_by{};
};

/// StorageCancellationRater loads storage cancellation before it reaches the ledger.
class StorageCancellationRater {
public:
    explicit StorageCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageCancellationInput& in) const;
    double rateCommissionByClass(const StorageCancellationInput& in) const;
    double rateReserve(const StorageCancellationInput& in) const;
    double rateLoading(const StorageCancellationInput& in) const;
    double rateExcessByClass(const StorageCancellationInput& in) const;
    std::vector<std::string> validate(const StorageCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
