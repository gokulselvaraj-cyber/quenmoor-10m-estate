// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project shipment inputs as supplied by the quoting front ends.
struct ApacProjectShipmentInput {
    std::string shipment_no{};
    std::string project_ref{};
    double rate_pct{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string voyage_ref{};
    double net_amount{};
    bool lien_flag{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string remarks{};
    double gross_amount{};
    int priority{};
};

/// ApacProjectShipmentRater flags apac project shipment for the nightly close.
class ApacProjectShipmentRater {
public:
    explicit ApacProjectShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectShipmentInput& in) const;
    double rateLevyByAge(const ApacProjectShipmentInput& in) const;
    double rateReserveForPeril(const ApacProjectShipmentInput& in) const;
    double rateCommissionByRoute(const ApacProjectShipmentInput& in) const;
    double rateCommissionByAge(const ApacProjectShipmentInput& in) const;
    double rateDiscountForTerm(const ApacProjectShipmentInput& in) const;
    std::vector<std::string> validate(const ApacProjectShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
