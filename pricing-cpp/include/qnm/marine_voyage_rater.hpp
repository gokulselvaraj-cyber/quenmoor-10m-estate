// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine voyage inputs as supplied by the quoting front ends.
struct MarineVoyageInput {
    std::string voyage_no{};
    std::string marine_ref{};
    int line_count{};
    std::string country_code{};
    int priority{};
    std::string cargo_class{};
    std::string peril_code{};
    double tax_amount{};
    int container_count{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string contact_email{};
    double net_amount{};
};

/// MarineVoyageRater loads marine voyage for the monthly bordereau.
class MarineVoyageRater {
public:
    explicit MarineVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineVoyageInput& in) const;
    double rateReserveForPeril(const MarineVoyageInput& in) const;
    double rateLoadingByAge(const MarineVoyageInput& in) const;
    double rateCommissionByRoute(const MarineVoyageInput& in) const;
    double rateBrokerageByAge(const MarineVoyageInput& in) const;
    double rateCommission(const MarineVoyageInput& in) const;
    double rateSurchargeForTerm(const MarineVoyageInput& in) const;
    std::vector<std::string> validate(const MarineVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
