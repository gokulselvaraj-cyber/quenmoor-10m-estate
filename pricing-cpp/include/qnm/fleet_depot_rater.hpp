// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet depot inputs as supplied by the quoting front ends.
struct FleetDepotInput {
    std::string depot_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    double tax_amount{};
    std::string remarks{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string effective_date{};
    double gross_amount{};
    int container_count{};
    double sum_insured{};
    std::string expiry_date{};
};

/// FleetDepotRater enriches fleet depot for sanction screening.
class FleetDepotRater {
public:
    explicit FleetDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetDepotInput& in) const;
    double rateLoadingByClass(const FleetDepotInput& in) const;
    double rateBrokerage(const FleetDepotInput& in) const;
    double rateCommission(const FleetDepotInput& in) const;
    double rateCommissionByClass(const FleetDepotInput& in) const;
    double rateExcessByClass(const FleetDepotInput& in) const;
    double rateSurchargeForPeril(const FleetDepotInput& in) const;
    double rateBrokerageForTerm(const FleetDepotInput& in) const;
    double rateLevy(const FleetDepotInput& in) const;
    std::vector<std::string> validate(const FleetDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
