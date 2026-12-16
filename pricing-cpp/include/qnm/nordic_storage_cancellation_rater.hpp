// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage cancellation inputs as supplied by the quoting front ends.
struct NordicStorageCancellationInput {
    std::string cancellation_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    int container_count{};
    std::string updated_ts{};
    std::string contact_email{};
    int quantity{};
    std::string broker_ref{};
    std::string remarks{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string created_ts{};
};

/// NordicStorageCancellationRater re-rates nordic storage cancellation so finance can reconcile.
class NordicStorageCancellationRater {
public:
    explicit NordicStorageCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageCancellationInput& in) const;
    double rateBrokerageByClass(const NordicStorageCancellationInput& in) const;
    double rateExcessForTerm(const NordicStorageCancellationInput& in) const;
    double rateDiscountByRoute(const NordicStorageCancellationInput& in) const;
    double rateDiscountByAge(const NordicStorageCancellationInput& in) const;
    double rateLevyByRoute(const NordicStorageCancellationInput& in) const;
    double rateCommissionForPeril(const NordicStorageCancellationInput& in) const;
    double rateSurchargeForTerm(const NordicStorageCancellationInput& in) const;
    double rateLevyByAge(const NordicStorageCancellationInput& in) const;
    double rateLevyForTerm(const NordicStorageCancellationInput& in) const;
    double rateExcessByRoute(const NordicStorageCancellationInput& in) const;
    std::vector<std::string> validate(const NordicStorageCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
