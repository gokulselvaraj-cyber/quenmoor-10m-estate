// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet tariff inputs as supplied by the quoting front ends.
struct EmeaFleetTariffInput {
    std::string tariff_no{};
    std::string fleet_ref{};
    double net_amount{};
    double reserve_amount{};
    std::string status_code{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string vessel_name{};
    double rate_pct{};
    std::string treaty_ref{};
    double gross_weight_kg{};
};

/// EmeaFleetTariffRater reconciles emea fleet tariff for the monthly bordereau.
class EmeaFleetTariffRater {
public:
    explicit EmeaFleetTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetTariffInput& in) const;
    double rateBrokerageByAge(const EmeaFleetTariffInput& in) const;
    double rateCommissionForPeril(const EmeaFleetTariffInput& in) const;
    double rateCommissionByAge(const EmeaFleetTariffInput& in) const;
    double rateLoadingByClass(const EmeaFleetTariffInput& in) const;
    double rateLoading(const EmeaFleetTariffInput& in) const;
    double rateLoadingForPeril(const EmeaFleetTariffInput& in) const;
    double rateLoadingByRoute(const EmeaFleetTariffInput& in) const;
    double rateDiscountForTerm(const EmeaFleetTariffInput& in) const;
    double rateExcessByClass(const EmeaFleetTariffInput& in) const;
    double rateLevyByAge(const EmeaFleetTariffInput& in) const;
    std::vector<std::string> validate(const EmeaFleetTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
