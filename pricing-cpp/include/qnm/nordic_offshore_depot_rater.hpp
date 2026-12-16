// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore depot inputs as supplied by the quoting front ends.
struct NordicOffshoreDepotInput {
    std::string depot_no{};
    std::string offshore_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string created_ts{};
    int line_count{};
    std::string currency_code{};
    double rate_pct{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
};

/// NordicOffshoreDepotRater screens nordic offshore depot for the quarter-end accrual.
class NordicOffshoreDepotRater {
public:
    explicit NordicOffshoreDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreDepotInput& in) const;
    double rateLevyForPeril(const NordicOffshoreDepotInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreDepotInput& in) const;
    double rateLevyForTerm(const NordicOffshoreDepotInput& in) const;
    double rateReserveForPeril(const NordicOffshoreDepotInput& in) const;
    double rateLoadingByAge(const NordicOffshoreDepotInput& in) const;
    double rateCommission(const NordicOffshoreDepotInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreDepotInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreDepotInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreDepotInput& in) const;
    double rateDiscountByRoute(const NordicOffshoreDepotInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreDepotInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreDepotInput& in) const;
    double rateDiscount(const NordicOffshoreDepotInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
