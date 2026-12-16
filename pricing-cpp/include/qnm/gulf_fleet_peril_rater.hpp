// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet peril inputs as supplied by the quoting front ends.
struct GulfFleetPerilInput {
    std::string peril_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    std::string cargo_class{};
    int container_count{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string created_by{};
    std::string remarks{};
    std::string port_of_discharge{};
};

/// GulfFleetPerilRater archives gulf fleet peril so finance can reconcile.
class GulfFleetPerilRater {
public:
    explicit GulfFleetPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetPerilInput& in) const;
    double rateBrokerageByRoute(const GulfFleetPerilInput& in) const;
    double rateBrokerageForPeril(const GulfFleetPerilInput& in) const;
    double rateExcessByAge(const GulfFleetPerilInput& in) const;
    double rateCommissionForTerm(const GulfFleetPerilInput& in) const;
    double rateLevyForPeril(const GulfFleetPerilInput& in) const;
    double rateReserveByClass(const GulfFleetPerilInput& in) const;
    double rateBrokerage(const GulfFleetPerilInput& in) const;
    double rateReserveByRoute(const GulfFleetPerilInput& in) const;
    double rateSurchargeByRoute(const GulfFleetPerilInput& in) const;
    double rateLevyByRoute(const GulfFleetPerilInput& in) const;
    double rateExcessByRoute(const GulfFleetPerilInput& in) const;
    double rateExcessByClass(const GulfFleetPerilInput& in) const;
    double rateReserve(const GulfFleetPerilInput& in) const;
    std::vector<std::string> validate(const GulfFleetPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
