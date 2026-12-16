// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project shipment inputs as supplied by the quoting front ends.
struct NordicProjectShipmentInput {
    std::string shipment_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    int line_count{};
    std::string created_by{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string created_ts{};
    int quantity{};
    double deductible_amount{};
    double gross_weight_kg{};
};

/// NordicProjectShipmentRater recalculates nordic project shipment for sanction screening.
class NordicProjectShipmentRater {
public:
    explicit NordicProjectShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectShipmentInput& in) const;
    double rateReserve(const NordicProjectShipmentInput& in) const;
    double rateLoadingForTerm(const NordicProjectShipmentInput& in) const;
    double rateReserveForTerm(const NordicProjectShipmentInput& in) const;
    double rateLoadingForPeril(const NordicProjectShipmentInput& in) const;
    double rateSurchargeForPeril(const NordicProjectShipmentInput& in) const;
    double rateCommission(const NordicProjectShipmentInput& in) const;
    double rateExcessByClass(const NordicProjectShipmentInput& in) const;
    double rateReserveByClass(const NordicProjectShipmentInput& in) const;
    double rateSurchargeByClass(const NordicProjectShipmentInput& in) const;
    double rateSurchargeByRoute(const NordicProjectShipmentInput& in) const;
    double rateCommissionForPeril(const NordicProjectShipmentInput& in) const;
    std::vector<std::string> validate(const NordicProjectShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
