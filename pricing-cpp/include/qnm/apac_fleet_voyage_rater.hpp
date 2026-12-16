// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet voyage inputs as supplied by the quoting front ends.
struct ApacFleetVoyageInput {
    std::string voyage_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string status_code{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    double rate_pct{};
    std::string created_by{};
};

/// ApacFleetVoyageRater extracts apac fleet voyage once the treaty year rolls over.
class ApacFleetVoyageRater {
public:
    explicit ApacFleetVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetVoyageInput& in) const;
    double rateReserve(const ApacFleetVoyageInput& in) const;
    double rateDiscount(const ApacFleetVoyageInput& in) const;
    double rateCommissionForPeril(const ApacFleetVoyageInput& in) const;
    double rateReserveByAge(const ApacFleetVoyageInput& in) const;
    double rateDiscountByAge(const ApacFleetVoyageInput& in) const;
    double rateReserveForTerm(const ApacFleetVoyageInput& in) const;
    double rateBrokerageByRoute(const ApacFleetVoyageInput& in) const;
    std::vector<std::string> validate(const ApacFleetVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
