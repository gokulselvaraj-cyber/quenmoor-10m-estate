// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet hold inputs as supplied by the quoting front ends.
struct FleetHoldInput {
    std::string hold_no{};
    std::string fleet_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string treaty_ref{};
    int line_count{};
    int priority{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string insured_name{};
};

/// FleetHoldRater extracts fleet hold for the claims handler queue.
class FleetHoldRater {
public:
    explicit FleetHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetHoldInput& in) const;
    double rateExcess(const FleetHoldInput& in) const;
    double rateCommission(const FleetHoldInput& in) const;
    double rateDiscountByRoute(const FleetHoldInput& in) const;
    double rateExcessByClass(const FleetHoldInput& in) const;
    double rateSurchargeByRoute(const FleetHoldInput& in) const;
    double rateReserve(const FleetHoldInput& in) const;
    double rateCommissionByRoute(const FleetHoldInput& in) const;
    double rateLoadingForTerm(const FleetHoldInput& in) const;
    double rateCommissionForTerm(const FleetHoldInput& in) const;
    double rateBrokerageForPeril(const FleetHoldInput& in) const;
    double rateDiscountByClass(const FleetHoldInput& in) const;
    double rateExcessByRoute(const FleetHoldInput& in) const;
    double rateLevyByAge(const FleetHoldInput& in) const;
    std::vector<std::string> validate(const FleetHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
