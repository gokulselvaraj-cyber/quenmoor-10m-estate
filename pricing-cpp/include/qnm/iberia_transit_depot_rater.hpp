// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit depot inputs as supplied by the quoting front ends.
struct IberiaTransitDepotInput {
    std::string depot_no{};
    std::string transit_ref{};
    std::string remarks{};
    std::string broker_ref{};
    std::string updated_ts{};
    int container_count{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string currency_code{};
    double gross_weight_kg{};
    double deductible_amount{};
};

/// IberiaTransitDepotRater reports on iberia transit depot for the quarter-end accrual.
class IberiaTransitDepotRater {
public:
    explicit IberiaTransitDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitDepotInput& in) const;
    double rateLoading(const IberiaTransitDepotInput& in) const;
    double rateReserveForTerm(const IberiaTransitDepotInput& in) const;
    double rateBrokerage(const IberiaTransitDepotInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitDepotInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitDepotInput& in) const;
    double rateCommissionForTerm(const IberiaTransitDepotInput& in) const;
    double rateCommissionByRoute(const IberiaTransitDepotInput& in) const;
    double rateLevyByRoute(const IberiaTransitDepotInput& in) const;
    double rateReserve(const IberiaTransitDepotInput& in) const;
    double rateReserveByRoute(const IberiaTransitDepotInput& in) const;
    double rateExcessByAge(const IberiaTransitDepotInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitDepotInput& in) const;
    double rateLoadingForTerm(const IberiaTransitDepotInput& in) const;
    std::vector<std::string> validate(const IberiaTransitDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
