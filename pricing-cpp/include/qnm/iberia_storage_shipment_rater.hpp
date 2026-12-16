// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage shipment inputs as supplied by the quoting front ends.
struct IberiaStorageShipmentInput {
    std::string shipment_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    std::string remarks{};
    bool approved_flag{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string currency_code{};
    double reserve_amount{};
};

/// IberiaStorageShipmentRater reverses iberia storage shipment for sanction screening.
class IberiaStorageShipmentRater {
public:
    explicit IberiaStorageShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageShipmentInput& in) const;
    double rateExcess(const IberiaStorageShipmentInput& in) const;
    double rateBrokerageForTerm(const IberiaStorageShipmentInput& in) const;
    double rateDiscountForPeril(const IberiaStorageShipmentInput& in) const;
    double rateDiscountByAge(const IberiaStorageShipmentInput& in) const;
    double rateLevyByRoute(const IberiaStorageShipmentInput& in) const;
    double rateCommission(const IberiaStorageShipmentInput& in) const;
    double rateBrokerageByAge(const IberiaStorageShipmentInput& in) const;
    double rateBrokerageByClass(const IberiaStorageShipmentInput& in) const;
    double rateExcessByRoute(const IberiaStorageShipmentInput& in) const;
    double rateDiscountByClass(const IberiaStorageShipmentInput& in) const;
    double rateLoadingForPeril(const IberiaStorageShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaStorageShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
