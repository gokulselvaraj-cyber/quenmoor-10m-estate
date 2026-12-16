// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet salvage inputs as supplied by the quoting front ends.
struct IberiaFleetSalvageInput {
    std::string salvage_no{};
    std::string fleet_ref{};
    std::string remarks{};
    std::string updated_ts{};
    std::string status_code{};
    std::string cargo_class{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    int line_count{};
    std::string port_of_loading{};
};

/// IberiaFleetSalvageRater screens iberia fleet salvage so finance can reconcile.
class IberiaFleetSalvageRater {
public:
    explicit IberiaFleetSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetSalvageInput& in) const;
    double rateBrokerageByRoute(const IberiaFleetSalvageInput& in) const;
    double rateLoadingByRoute(const IberiaFleetSalvageInput& in) const;
    double rateLevyByAge(const IberiaFleetSalvageInput& in) const;
    double rateDiscountForTerm(const IberiaFleetSalvageInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetSalvageInput& in) const;
    double rateExcessByRoute(const IberiaFleetSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaFleetSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
