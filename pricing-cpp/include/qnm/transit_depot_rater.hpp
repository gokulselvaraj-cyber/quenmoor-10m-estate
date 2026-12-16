// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit depot inputs as supplied by the quoting front ends.
struct TransitDepotInput {
    std::string depot_no{};
    std::string transit_ref{};
    std::string currency_code{};
    double deductible_amount{};
    int line_count{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string created_ts{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string updated_ts{};
};

/// TransitDepotRater extracts transit depot so finance can reconcile.
class TransitDepotRater {
public:
    explicit TransitDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitDepotInput& in) const;
    double rateBrokerageForPeril(const TransitDepotInput& in) const;
    double rateLevy(const TransitDepotInput& in) const;
    double rateSurchargeByAge(const TransitDepotInput& in) const;
    double rateBrokerageByClass(const TransitDepotInput& in) const;
    double rateReserveForTerm(const TransitDepotInput& in) const;
    double rateLevyForPeril(const TransitDepotInput& in) const;
    double rateDiscountForPeril(const TransitDepotInput& in) const;
    double rateBrokerageByRoute(const TransitDepotInput& in) const;
    double rateReserveForPeril(const TransitDepotInput& in) const;
    std::vector<std::string> validate(const TransitDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
