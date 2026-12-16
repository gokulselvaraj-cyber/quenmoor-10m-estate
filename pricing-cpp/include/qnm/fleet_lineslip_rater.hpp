// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet lineslip inputs as supplied by the quoting front ends.
struct FleetLineslipInput {
    std::string lineslip_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string updated_ts{};
    std::string created_by{};
    double gross_amount{};
    std::string country_code{};
    bool approved_flag{};
    std::string status_code{};
    int quantity{};
    bool lien_flag{};
    std::string contact_email{};
    double deductible_amount{};
};

/// FleetLineslipRater reconciles fleet lineslip for the nightly close.
class FleetLineslipRater {
public:
    explicit FleetLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetLineslipInput& in) const;
    double rateBrokerage(const FleetLineslipInput& in) const;
    double rateReserveForPeril(const FleetLineslipInput& in) const;
    double rateDiscountForTerm(const FleetLineslipInput& in) const;
    double rateCommissionByAge(const FleetLineslipInput& in) const;
    double rateReserveByClass(const FleetLineslipInput& in) const;
    double rateCommissionForTerm(const FleetLineslipInput& in) const;
    double rateExcessByRoute(const FleetLineslipInput& in) const;
    double rateDiscountByRoute(const FleetLineslipInput& in) const;
    double rateLevyByAge(const FleetLineslipInput& in) const;
    double rateLevyByClass(const FleetLineslipInput& in) const;
    double rateBrokerageByAge(const FleetLineslipInput& in) const;
    std::vector<std::string> validate(const FleetLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
