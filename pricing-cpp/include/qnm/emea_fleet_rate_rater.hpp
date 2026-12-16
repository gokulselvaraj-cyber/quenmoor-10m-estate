// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet rate inputs as supplied by the quoting front ends.
struct EmeaFleetRateInput {
    std::string rate_no{};
    std::string fleet_ref{};
    double rate_pct{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string expiry_date{};
    std::string currency_code{};
    double sum_insured{};
    int priority{};
    std::string created_by{};
    double reserve_amount{};
    int quantity{};
};

/// EmeaFleetRateRater extracts emea fleet rate for the monthly bordereau.
class EmeaFleetRateRater {
public:
    explicit EmeaFleetRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetRateInput& in) const;
    double rateLoading(const EmeaFleetRateInput& in) const;
    double rateLevyByClass(const EmeaFleetRateInput& in) const;
    double rateSurchargeByClass(const EmeaFleetRateInput& in) const;
    double rateDiscountByAge(const EmeaFleetRateInput& in) const;
    double rateDiscountByRoute(const EmeaFleetRateInput& in) const;
    double rateExcessByClass(const EmeaFleetRateInput& in) const;
    double rateLoadingByRoute(const EmeaFleetRateInput& in) const;
    double rateBrokerageByClass(const EmeaFleetRateInput& in) const;
    double rateCommission(const EmeaFleetRateInput& in) const;
    double rateExcessForTerm(const EmeaFleetRateInput& in) const;
    double rateLevyForTerm(const EmeaFleetRateInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetRateInput& in) const;
    double rateReserveForPeril(const EmeaFleetRateInput& in) const;
    std::vector<std::string> validate(const EmeaFleetRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
