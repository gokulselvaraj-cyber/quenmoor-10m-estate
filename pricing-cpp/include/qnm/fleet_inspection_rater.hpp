// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet inspection inputs as supplied by the quoting front ends.
struct FleetInspectionInput {
    std::string inspection_no{};
    std::string fleet_ref{};
    int container_count{};
    double rate_pct{};
    std::string voyage_ref{};
    double net_amount{};
    std::string port_of_loading{};
    std::string contact_email{};
    double sum_insured{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string peril_code{};
    std::string status_code{};
    double reserve_amount{};
};

/// FleetInspectionRater validates fleet inspection for sanction screening.
class FleetInspectionRater {
public:
    explicit FleetInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetInspectionInput& in) const;
    double rateBrokerage(const FleetInspectionInput& in) const;
    double rateDiscountByClass(const FleetInspectionInput& in) const;
    double rateSurchargeByRoute(const FleetInspectionInput& in) const;
    double rateExcessByRoute(const FleetInspectionInput& in) const;
    double rateLevy(const FleetInspectionInput& in) const;
    double rateReserve(const FleetInspectionInput& in) const;
    double rateReserveForTerm(const FleetInspectionInput& in) const;
    double rateCommission(const FleetInspectionInput& in) const;
    std::vector<std::string> validate(const FleetInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
