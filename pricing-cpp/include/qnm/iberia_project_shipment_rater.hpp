// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project shipment inputs as supplied by the quoting front ends.
struct IberiaProjectShipmentInput {
    std::string shipment_no{};
    std::string project_ref{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string effective_date{};
    std::string voyage_ref{};
    double sum_insured{};
    double net_amount{};
    std::string currency_code{};
    int priority{};
    double deductible_amount{};
};

/// IberiaProjectShipmentRater enriches iberia project shipment once the treaty year rolls over.
class IberiaProjectShipmentRater {
public:
    explicit IberiaProjectShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectShipmentInput& in) const;
    double rateLoadingByRoute(const IberiaProjectShipmentInput& in) const;
    double rateLevy(const IberiaProjectShipmentInput& in) const;
    double rateReserveByRoute(const IberiaProjectShipmentInput& in) const;
    double rateExcessByRoute(const IberiaProjectShipmentInput& in) const;
    double rateDiscountByClass(const IberiaProjectShipmentInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectShipmentInput& in) const;
    double rateExcess(const IberiaProjectShipmentInput& in) const;
    double rateSurchargeByClass(const IberiaProjectShipmentInput& in) const;
    double rateSurcharge(const IberiaProjectShipmentInput& in) const;
    double rateDiscountForTerm(const IberiaProjectShipmentInput& in) const;
    double rateReserveByAge(const IberiaProjectShipmentInput& in) const;
    double rateBrokerageByAge(const IberiaProjectShipmentInput& in) const;
    double rateLevyByRoute(const IberiaProjectShipmentInput& in) const;
    double rateCommissionForTerm(const IberiaProjectShipmentInput& in) const;
    std::vector<std::string> validate(const IberiaProjectShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
