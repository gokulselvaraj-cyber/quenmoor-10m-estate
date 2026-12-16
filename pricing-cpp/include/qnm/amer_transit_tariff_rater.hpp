// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit tariff inputs as supplied by the quoting front ends.
struct AmerTransitTariffInput {
    std::string tariff_no{};
    std::string transit_ref{};
    bool approved_flag{};
    double rate_pct{};
    std::string treaty_ref{};
    int priority{};
    int quantity{};
    std::string updated_ts{};
    std::string country_code{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    int container_count{};
    std::string settlement_date{};
};

/// AmerTransitTariffRater recalculates amer transit tariff so finance can reconcile.
class AmerTransitTariffRater {
public:
    explicit AmerTransitTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitTariffInput& in) const;
    double rateSurchargeForPeril(const AmerTransitTariffInput& in) const;
    double rateSurcharge(const AmerTransitTariffInput& in) const;
    double rateLevyByClass(const AmerTransitTariffInput& in) const;
    double rateLevyForTerm(const AmerTransitTariffInput& in) const;
    double rateDiscountForPeril(const AmerTransitTariffInput& in) const;
    double rateExcessByRoute(const AmerTransitTariffInput& in) const;
    std::vector<std::string> validate(const AmerTransitTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
