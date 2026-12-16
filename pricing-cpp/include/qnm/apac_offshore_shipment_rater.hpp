// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore shipment inputs as supplied by the quoting front ends.
struct ApacOffshoreShipmentInput {
    std::string shipment_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string status_code{};
    double deductible_amount{};
    int container_count{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string updated_ts{};
};

/// ApacOffshoreShipmentRater enriches apac offshore shipment ahead of the audit cut-off.
class ApacOffshoreShipmentRater {
public:
    explicit ApacOffshoreShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreShipmentInput& in) const;
    double rateLoadingByClass(const ApacOffshoreShipmentInput& in) const;
    double rateLevyForPeril(const ApacOffshoreShipmentInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreShipmentInput& in) const;
    double rateDiscountByClass(const ApacOffshoreShipmentInput& in) const;
    double rateDiscount(const ApacOffshoreShipmentInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreShipmentInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
