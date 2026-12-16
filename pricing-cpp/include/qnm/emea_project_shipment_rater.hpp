// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project shipment inputs as supplied by the quoting front ends.
struct EmeaProjectShipmentInput {
    std::string shipment_no{};
    std::string project_ref{};
    int line_count{};
    bool approved_flag{};
    int quantity{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string created_by{};
    std::string effective_date{};
};

/// EmeaProjectShipmentRater reverses emea project shipment for sanction screening.
class EmeaProjectShipmentRater {
public:
    explicit EmeaProjectShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectShipmentInput& in) const;
    double rateExcessByClass(const EmeaProjectShipmentInput& in) const;
    double rateReserveForTerm(const EmeaProjectShipmentInput& in) const;
    double rateReserveForPeril(const EmeaProjectShipmentInput& in) const;
    double rateLoadingByAge(const EmeaProjectShipmentInput& in) const;
    double rateDiscountByRoute(const EmeaProjectShipmentInput& in) const;
    double rateCommissionByClass(const EmeaProjectShipmentInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectShipmentInput& in) const;
    double rateDiscountForTerm(const EmeaProjectShipmentInput& in) const;
    double rateBrokerageByRoute(const EmeaProjectShipmentInput& in) const;
    double rateSurcharge(const EmeaProjectShipmentInput& in) const;
    std::vector<std::string> validate(const EmeaProjectShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
