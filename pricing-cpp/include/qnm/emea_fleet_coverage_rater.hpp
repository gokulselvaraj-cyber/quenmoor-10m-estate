// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet coverage inputs as supplied by the quoting front ends.
struct EmeaFleetCoverageInput {
    std::string coverage_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string country_code{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string status_code{};
};

/// EmeaFleetCoverageRater reports on emea fleet coverage for the monthly bordereau.
class EmeaFleetCoverageRater {
public:
    explicit EmeaFleetCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetCoverageInput& in) const;
    double rateSurchargeByAge(const EmeaFleetCoverageInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetCoverageInput& in) const;
    double rateReserve(const EmeaFleetCoverageInput& in) const;
    double rateReserveByRoute(const EmeaFleetCoverageInput& in) const;
    double rateDiscountByClass(const EmeaFleetCoverageInput& in) const;
    double rateLoadingByRoute(const EmeaFleetCoverageInput& in) const;
    double rateBrokerageByAge(const EmeaFleetCoverageInput& in) const;
    double rateLoadingByAge(const EmeaFleetCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaFleetCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
