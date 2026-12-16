// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull tariff inputs as supplied by the quoting front ends.
struct EmeaHullTariffInput {
    std::string tariff_no{};
    std::string hull_ref{};
    double rate_pct{};
    int line_count{};
    std::string vessel_name{};
    std::string broker_ref{};
    double sum_insured{};
    double gross_weight_kg{};
    int container_count{};
    std::string created_ts{};
    std::string country_code{};
    std::string settlement_date{};
    double deductible_amount{};
};

/// EmeaHullTariffRater enriches emea hull tariff for the monthly bordereau.
class EmeaHullTariffRater {
public:
    explicit EmeaHullTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullTariffInput& in) const;
    double rateLoadingByRoute(const EmeaHullTariffInput& in) const;
    double rateReserveByRoute(const EmeaHullTariffInput& in) const;
    double rateSurchargeForPeril(const EmeaHullTariffInput& in) const;
    double rateReserveForPeril(const EmeaHullTariffInput& in) const;
    double rateCommission(const EmeaHullTariffInput& in) const;
    double rateDiscount(const EmeaHullTariffInput& in) const;
    double rateBrokerageByAge(const EmeaHullTariffInput& in) const;
    double rateSurchargeByClass(const EmeaHullTariffInput& in) const;
    std::vector<std::string> validate(const EmeaHullTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
