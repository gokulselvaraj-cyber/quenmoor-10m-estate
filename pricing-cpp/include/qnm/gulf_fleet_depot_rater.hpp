// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet depot inputs as supplied by the quoting front ends.
struct GulfFleetDepotInput {
    std::string depot_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    std::string effective_date{};
    bool lien_flag{};
    std::string insured_name{};
    int container_count{};
    std::string cargo_class{};
    std::string status_code{};
    std::string updated_ts{};
    double gross_weight_kg{};
    bool cancelled_flag{};
};

/// GulfFleetDepotRater re-rates gulf fleet depot for sanction screening.
class GulfFleetDepotRater {
public:
    explicit GulfFleetDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetDepotInput& in) const;
    double rateExcessForPeril(const GulfFleetDepotInput& in) const;
    double rateLoadingForPeril(const GulfFleetDepotInput& in) const;
    double rateReserveForTerm(const GulfFleetDepotInput& in) const;
    double rateDiscountForTerm(const GulfFleetDepotInput& in) const;
    double rateLevyForTerm(const GulfFleetDepotInput& in) const;
    double rateBrokerageByRoute(const GulfFleetDepotInput& in) const;
    double rateCommissionByClass(const GulfFleetDepotInput& in) const;
    double rateDiscountForPeril(const GulfFleetDepotInput& in) const;
    double rateExcessByRoute(const GulfFleetDepotInput& in) const;
    double rateExcess(const GulfFleetDepotInput& in) const;
    double rateLevyByRoute(const GulfFleetDepotInput& in) const;
    std::vector<std::string> validate(const GulfFleetDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
