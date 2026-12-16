// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage shipment inputs as supplied by the quoting front ends.
struct AmerStorageShipmentInput {
    std::string shipment_no{};
    std::string storage_ref{};
    std::string contact_email{};
    std::string cargo_class{};
    int line_count{};
    bool lien_flag{};
    int container_count{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string settlement_date{};
};

/// AmerStorageShipmentRater validates amer storage shipment when the surveyor report arrives.
class AmerStorageShipmentRater {
public:
    explicit AmerStorageShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageShipmentInput& in) const;
    double rateCommissionForTerm(const AmerStorageShipmentInput& in) const;
    double rateReserveByAge(const AmerStorageShipmentInput& in) const;
    double rateLoadingByRoute(const AmerStorageShipmentInput& in) const;
    double rateSurchargeByRoute(const AmerStorageShipmentInput& in) const;
    double rateBrokerageByRoute(const AmerStorageShipmentInput& in) const;
    double rateReserve(const AmerStorageShipmentInput& in) const;
    double rateLevyForTerm(const AmerStorageShipmentInput& in) const;
    double rateSurcharge(const AmerStorageShipmentInput& in) const;
    std::vector<std::string> validate(const AmerStorageShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
