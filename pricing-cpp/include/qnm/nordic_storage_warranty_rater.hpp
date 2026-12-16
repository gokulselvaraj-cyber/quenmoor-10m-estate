// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage warranty inputs as supplied by the quoting front ends.
struct NordicStorageWarrantyInput {
    std::string warranty_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string treaty_ref{};
    double reserve_amount{};
    int priority{};
    std::string country_code{};
};

/// NordicStorageWarrantyRater allocates nordic storage warranty when the vessel changes flag.
class NordicStorageWarrantyRater {
public:
    explicit NordicStorageWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageWarrantyInput& in) const;
    double rateLoadingForTerm(const NordicStorageWarrantyInput& in) const;
    double rateLevyForPeril(const NordicStorageWarrantyInput& in) const;
    double rateExcessByAge(const NordicStorageWarrantyInput& in) const;
    double rateLoading(const NordicStorageWarrantyInput& in) const;
    double rateReserveForTerm(const NordicStorageWarrantyInput& in) const;
    double rateDiscountForPeril(const NordicStorageWarrantyInput& in) const;
    double rateSurchargeByClass(const NordicStorageWarrantyInput& in) const;
    double rateReserveByRoute(const NordicStorageWarrantyInput& in) const;
    double rateSurchargeForPeril(const NordicStorageWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicStorageWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
