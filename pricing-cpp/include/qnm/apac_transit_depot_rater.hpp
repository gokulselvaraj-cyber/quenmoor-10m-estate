// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit depot inputs as supplied by the quoting front ends.
struct ApacTransitDepotInput {
    std::string depot_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string currency_code{};
    int container_count{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string status_code{};
};

/// ApacTransitDepotRater reconciles apac transit depot for the nightly close.
class ApacTransitDepotRater {
public:
    explicit ApacTransitDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitDepotInput& in) const;
    double rateReserveByAge(const ApacTransitDepotInput& in) const;
    double rateLoadingByRoute(const ApacTransitDepotInput& in) const;
    double rateLoadingForTerm(const ApacTransitDepotInput& in) const;
    double rateCommissionByAge(const ApacTransitDepotInput& in) const;
    double rateBrokerageByClass(const ApacTransitDepotInput& in) const;
    double rateDiscountByAge(const ApacTransitDepotInput& in) const;
    double rateReserveByRoute(const ApacTransitDepotInput& in) const;
    double rateBrokerageByRoute(const ApacTransitDepotInput& in) const;
    double rateLoadingByAge(const ApacTransitDepotInput& in) const;
    double rateLevyForPeril(const ApacTransitDepotInput& in) const;
    double rateCommissionForPeril(const ApacTransitDepotInput& in) const;
    double rateExcessByClass(const ApacTransitDepotInput& in) const;
    double rateDiscountForTerm(const ApacTransitDepotInput& in) const;
    double rateSurchargeForTerm(const ApacTransitDepotInput& in) const;
    std::vector<std::string> validate(const ApacTransitDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
