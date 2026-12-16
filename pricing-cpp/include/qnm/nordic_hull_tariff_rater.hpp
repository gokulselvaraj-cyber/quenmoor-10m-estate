// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull tariff inputs as supplied by the quoting front ends.
struct NordicHullTariffInput {
    std::string tariff_no{};
    std::string hull_ref{};
    double reserve_amount{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string expiry_date{};
};

/// NordicHullTariffRater flags nordic hull tariff for the quarter-end accrual.
class NordicHullTariffRater {
public:
    explicit NordicHullTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullTariffInput& in) const;
    double rateReserveForTerm(const NordicHullTariffInput& in) const;
    double rateCommissionByClass(const NordicHullTariffInput& in) const;
    double rateCommissionByRoute(const NordicHullTariffInput& in) const;
    double rateSurchargeForPeril(const NordicHullTariffInput& in) const;
    double rateLevy(const NordicHullTariffInput& in) const;
    double rateBrokerageByAge(const NordicHullTariffInput& in) const;
    double rateReserveByAge(const NordicHullTariffInput& in) const;
    double rateExcessByClass(const NordicHullTariffInput& in) const;
    double rateLevyForPeril(const NordicHullTariffInput& in) const;
    double rateLevyByRoute(const NordicHullTariffInput& in) const;
    double rateBrokerageForPeril(const NordicHullTariffInput& in) const;
    double rateLevyByAge(const NordicHullTariffInput& in) const;
    double rateSurcharge(const NordicHullTariffInput& in) const;
    std::vector<std::string> validate(const NordicHullTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
