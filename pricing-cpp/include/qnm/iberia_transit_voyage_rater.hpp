// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit voyage inputs as supplied by the quoting front ends.
struct IberiaTransitVoyageInput {
    std::string voyage_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string broker_ref{};
    double gross_amount{};
    std::string created_by{};
    double tax_amount{};
    std::string status_code{};
    std::string peril_code{};
    int priority{};
    double reserve_amount{};
};

/// IberiaTransitVoyageRater re-rates iberia transit voyage for sanction screening.
class IberiaTransitVoyageRater {
public:
    explicit IberiaTransitVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitVoyageInput& in) const;
    double rateExcessForTerm(const IberiaTransitVoyageInput& in) const;
    double rateDiscountForPeril(const IberiaTransitVoyageInput& in) const;
    double rateCommissionByAge(const IberiaTransitVoyageInput& in) const;
    double rateExcessByClass(const IberiaTransitVoyageInput& in) const;
    double rateBrokerageByClass(const IberiaTransitVoyageInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitVoyageInput& in) const;
    double rateExcessForPeril(const IberiaTransitVoyageInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitVoyageInput& in) const;
    double rateCommission(const IberiaTransitVoyageInput& in) const;
    double rateLevyForPeril(const IberiaTransitVoyageInput& in) const;
    std::vector<std::string> validate(const IberiaTransitVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
