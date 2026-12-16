// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet depot inputs as supplied by the quoting front ends.
struct ApacFleetDepotInput {
    std::string depot_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string updated_ts{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string currency_code{};
};

/// ApacFleetDepotRater allocates apac fleet depot when the surveyor report arrives.
class ApacFleetDepotRater {
public:
    explicit ApacFleetDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetDepotInput& in) const;
    double rateReserveByClass(const ApacFleetDepotInput& in) const;
    double rateLevyForTerm(const ApacFleetDepotInput& in) const;
    double rateDiscountForTerm(const ApacFleetDepotInput& in) const;
    double rateLoadingByClass(const ApacFleetDepotInput& in) const;
    double rateDiscount(const ApacFleetDepotInput& in) const;
    double rateCommissionByRoute(const ApacFleetDepotInput& in) const;
    double rateReserveByRoute(const ApacFleetDepotInput& in) const;
    double rateCommissionByAge(const ApacFleetDepotInput& in) const;
    double rateLevyForPeril(const ApacFleetDepotInput& in) const;
    double rateLoadingByAge(const ApacFleetDepotInput& in) const;
    std::vector<std::string> validate(const ApacFleetDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
