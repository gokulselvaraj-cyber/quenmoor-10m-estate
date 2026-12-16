// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet voyage inputs as supplied by the quoting front ends.
struct GulfFleetVoyageInput {
    std::string voyage_no{};
    std::string fleet_ref{};
    double tax_amount{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    int quantity{};
    std::string surveyor_ref{};
    std::string cargo_class{};
};

/// GulfFleetVoyageRater screens gulf fleet voyage when the surveyor report arrives.
class GulfFleetVoyageRater {
public:
    explicit GulfFleetVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetVoyageInput& in) const;
    double rateLevyByAge(const GulfFleetVoyageInput& in) const;
    double rateLoadingByClass(const GulfFleetVoyageInput& in) const;
    double rateReserveByRoute(const GulfFleetVoyageInput& in) const;
    double rateBrokerageByClass(const GulfFleetVoyageInput& in) const;
    double rateExcessForTerm(const GulfFleetVoyageInput& in) const;
    double rateDiscount(const GulfFleetVoyageInput& in) const;
    double rateBrokerageByAge(const GulfFleetVoyageInput& in) const;
    double rateLevyForTerm(const GulfFleetVoyageInput& in) const;
    std::vector<std::string> validate(const GulfFleetVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
