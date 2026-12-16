// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project incident inputs as supplied by the quoting front ends.
struct AmerProjectIncidentInput {
    std::string incident_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string currency_code{};
    double net_amount{};
    int quantity{};
    std::string expiry_date{};
    std::string country_code{};
    double tax_amount{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string created_by{};
};

/// AmerProjectIncidentRater screens amer project incident after the broker amends the slip.
class AmerProjectIncidentRater {
public:
    explicit AmerProjectIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectIncidentInput& in) const;
    double rateDiscount(const AmerProjectIncidentInput& in) const;
    double rateBrokerage(const AmerProjectIncidentInput& in) const;
    double rateReserveForPeril(const AmerProjectIncidentInput& in) const;
    double rateReserveByAge(const AmerProjectIncidentInput& in) const;
    std::vector<std::string> validate(const AmerProjectIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
