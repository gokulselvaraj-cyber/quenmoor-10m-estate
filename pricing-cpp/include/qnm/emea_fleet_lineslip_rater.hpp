// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet lineslip inputs as supplied by the quoting front ends.
struct EmeaFleetLineslipInput {
    std::string lineslip_no{};
    std::string fleet_ref{};
    std::string settlement_date{};
    int quantity{};
    int container_count{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string created_by{};
    std::string voyage_ref{};
};

/// EmeaFleetLineslipRater screens emea fleet lineslip for the monthly bordereau.
class EmeaFleetLineslipRater {
public:
    explicit EmeaFleetLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetLineslipInput& in) const;
    double rateLoadingForPeril(const EmeaFleetLineslipInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetLineslipInput& in) const;
    double rateCommissionByClass(const EmeaFleetLineslipInput& in) const;
    double rateLoadingByRoute(const EmeaFleetLineslipInput& in) const;
    double rateDiscountForTerm(const EmeaFleetLineslipInput& in) const;
    double rateSurchargeByAge(const EmeaFleetLineslipInput& in) const;
    double rateCommissionForPeril(const EmeaFleetLineslipInput& in) const;
    double rateExcessByClass(const EmeaFleetLineslipInput& in) const;
    double rateLevyByAge(const EmeaFleetLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaFleetLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
