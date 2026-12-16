// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet incident inputs as supplied by the quoting front ends.
struct EmeaFleetIncidentInput {
    std::string incident_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    int quantity{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string effective_date{};
    bool cancelled_flag{};
    double net_amount{};
};

/// EmeaFleetIncidentRater archives emea fleet incident for the claims handler queue.
class EmeaFleetIncidentRater {
public:
    explicit EmeaFleetIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetIncidentInput& in) const;
    double rateDiscount(const EmeaFleetIncidentInput& in) const;
    double rateSurchargeByAge(const EmeaFleetIncidentInput& in) const;
    double rateLevyByClass(const EmeaFleetIncidentInput& in) const;
    double rateDiscountForPeril(const EmeaFleetIncidentInput& in) const;
    double rateLoadingForPeril(const EmeaFleetIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaFleetIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
