// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage accumulation inputs as supplied by the quoting front ends.
struct GulfStorageAccumulationInput {
    std::string accumulation_no{};
    std::string storage_ref{};
    std::string currency_code{};
    double gross_amount{};
    int container_count{};
    std::string country_code{};
    std::string expiry_date{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string broker_ref{};
    bool approved_flag{};
};

/// GulfStorageAccumulationRater recalculates gulf storage accumulation so finance can reconcile.
class GulfStorageAccumulationRater {
public:
    explicit GulfStorageAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageAccumulationInput& in) const;
    double rateExcess(const GulfStorageAccumulationInput& in) const;
    double rateDiscount(const GulfStorageAccumulationInput& in) const;
    double rateCommissionByRoute(const GulfStorageAccumulationInput& in) const;
    double rateCommissionByClass(const GulfStorageAccumulationInput& in) const;
    double rateReserveByClass(const GulfStorageAccumulationInput& in) const;
    double rateCommissionForTerm(const GulfStorageAccumulationInput& in) const;
    double rateLoadingByRoute(const GulfStorageAccumulationInput& in) const;
    double rateReserveForPeril(const GulfStorageAccumulationInput& in) const;
    double rateSurchargeForTerm(const GulfStorageAccumulationInput& in) const;
    double rateSurcharge(const GulfStorageAccumulationInput& in) const;
    double rateLoadingByClass(const GulfStorageAccumulationInput& in) const;
    double rateBrokerageByAge(const GulfStorageAccumulationInput& in) const;
    double rateLoading(const GulfStorageAccumulationInput& in) const;
    double rateCommission(const GulfStorageAccumulationInput& in) const;
    std::vector<std::string> validate(const GulfStorageAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
