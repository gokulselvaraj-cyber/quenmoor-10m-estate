// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage warranty inputs as supplied by the quoting front ends.
struct StorageWarrantyInput {
    std::string warranty_no{};
    std::string storage_ref{};
    std::string effective_date{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string created_ts{};
    bool lien_flag{};
    double tax_amount{};
    double deductible_amount{};
    std::string created_by{};
    std::string port_of_discharge{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string peril_code{};
};

/// StorageWarrantyRater recalculates storage warranty for the claims handler queue.
class StorageWarrantyRater {
public:
    explicit StorageWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageWarrantyInput& in) const;
    double rateBrokerage(const StorageWarrantyInput& in) const;
    double rateReserveForTerm(const StorageWarrantyInput& in) const;
    double rateExcessByClass(const StorageWarrantyInput& in) const;
    double rateLoadingByRoute(const StorageWarrantyInput& in) const;
    double rateReserve(const StorageWarrantyInput& in) const;
    double rateBrokerageByAge(const StorageWarrantyInput& in) const;
    double rateDiscountByRoute(const StorageWarrantyInput& in) const;
    double rateSurcharge(const StorageWarrantyInput& in) const;
    double rateLevyByClass(const StorageWarrantyInput& in) const;
    double rateBrokerageByRoute(const StorageWarrantyInput& in) const;
    double rateSurchargeByRoute(const StorageWarrantyInput& in) const;
    double rateCommissionByAge(const StorageWarrantyInput& in) const;
    double rateExcessByRoute(const StorageWarrantyInput& in) const;
    double rateCommissionForPeril(const StorageWarrantyInput& in) const;
    std::vector<std::string> validate(const StorageWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
