// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit reconciliation inputs as supplied by the quoting front ends.
struct IberiaTransitReconciliationInput {
    std::string reconciliation_no{};
    std::string transit_ref{};
    double tax_amount{};
    bool cancelled_flag{};
    int priority{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string country_code{};
    bool lien_flag{};
    double reserve_amount{};
    double deductible_amount{};
    int quantity{};
};

/// IberiaTransitReconciliationRater extracts iberia transit reconciliation before it reaches the ledger.
class IberiaTransitReconciliationRater {
public:
    explicit IberiaTransitReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitReconciliationInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitReconciliationInput& in) const;
    double rateCommissionByRoute(const IberiaTransitReconciliationInput& in) const;
    double rateDiscountForPeril(const IberiaTransitReconciliationInput& in) const;
    double rateReserve(const IberiaTransitReconciliationInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitReconciliationInput& in) const;
    std::vector<std::string> validate(const IberiaTransitReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
