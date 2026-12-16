// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull depot inputs as supplied by the quoting front ends.
struct EmeaHullDepotInput {
    std::string depot_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string created_ts{};
    std::string effective_date{};
    std::string remarks{};
    std::string currency_code{};
    double exposure_amount{};
};

/// EmeaHullDepotRater re-rates emea hull depot for the quarter-end accrual.
class EmeaHullDepotRater {
public:
    explicit EmeaHullDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullDepotInput& in) const;
    double rateLevyForPeril(const EmeaHullDepotInput& in) const;
    double rateSurcharge(const EmeaHullDepotInput& in) const;
    double rateExcessForPeril(const EmeaHullDepotInput& in) const;
    double rateSurchargeByClass(const EmeaHullDepotInput& in) const;
    double rateBrokerageByAge(const EmeaHullDepotInput& in) const;
    double rateDiscountForTerm(const EmeaHullDepotInput& in) const;
    double rateCommissionForPeril(const EmeaHullDepotInput& in) const;
    std::vector<std::string> validate(const EmeaHullDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
