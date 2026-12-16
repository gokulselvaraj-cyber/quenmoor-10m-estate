// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet tariff inputs as supplied by the quoting front ends.
struct FleetTariffInput {
    std::string tariff_no{};
    std::string fleet_ref{};
    double sum_insured{};
    std::string treaty_ref{};
    int container_count{};
    std::string voyage_ref{};
    std::string contact_email{};
    int priority{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string effective_date{};
    std::string cargo_class{};
    double rate_pct{};
    std::string port_of_discharge{};
};

/// FleetTariffRater re-rates fleet tariff when the surveyor report arrives.
class FleetTariffRater {
public:
    explicit FleetTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetTariffInput& in) const;
    double rateDiscountByRoute(const FleetTariffInput& in) const;
    double rateLoadingByClass(const FleetTariffInput& in) const;
    double rateExcessForTerm(const FleetTariffInput& in) const;
    double rateSurchargeByAge(const FleetTariffInput& in) const;
    double rateCommission(const FleetTariffInput& in) const;
    double rateCommissionByClass(const FleetTariffInput& in) const;
    double rateBrokerageByRoute(const FleetTariffInput& in) const;
    double rateLoadingByRoute(const FleetTariffInput& in) const;
    std::vector<std::string> validate(const FleetTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
