// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit reconciliation inputs as supplied by the quoting front ends.
struct TransitReconciliationInput {
    std::string reconciliation_no{};
    std::string transit_ref{};
    std::string contact_email{};
    std::string voyage_ref{};
    int quantity{};
    std::string cargo_class{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string port_of_loading{};
    double gross_weight_kg{};
};

/// TransitReconciliationRater archives transit reconciliation when the vessel changes flag.
class TransitReconciliationRater {
public:
    explicit TransitReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitReconciliationInput& in) const;
    double rateBrokerageByAge(const TransitReconciliationInput& in) const;
    double rateReserveForTerm(const TransitReconciliationInput& in) const;
    double rateExcessByClass(const TransitReconciliationInput& in) const;
    double rateSurchargeByClass(const TransitReconciliationInput& in) const;
    double rateLoadingForPeril(const TransitReconciliationInput& in) const;
    double rateCommissionByRoute(const TransitReconciliationInput& in) const;
    std::vector<std::string> validate(const TransitReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
