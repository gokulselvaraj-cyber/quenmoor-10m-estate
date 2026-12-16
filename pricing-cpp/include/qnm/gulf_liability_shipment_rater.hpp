// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability shipment inputs as supplied by the quoting front ends.
struct GulfLiabilityShipmentInput {
    std::string shipment_no{};
    std::string liability_ref{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string port_of_loading{};
    int line_count{};
    std::string settlement_date{};
    double reserve_amount{};
    double deductible_amount{};
    int container_count{};
    std::string port_of_discharge{};
};

/// GulfLiabilityShipmentRater screens gulf liability shipment when the surveyor report arrives.
class GulfLiabilityShipmentRater {
public:
    explicit GulfLiabilityShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityShipmentInput& in) const;
    double rateExcessByAge(const GulfLiabilityShipmentInput& in) const;
    double rateCommissionForTerm(const GulfLiabilityShipmentInput& in) const;
    double rateReserveByClass(const GulfLiabilityShipmentInput& in) const;
    double rateLoadingByAge(const GulfLiabilityShipmentInput& in) const;
    double rateLevyByAge(const GulfLiabilityShipmentInput& in) const;
    double rateDiscountByRoute(const GulfLiabilityShipmentInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
