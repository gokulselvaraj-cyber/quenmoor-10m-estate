// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine slip inputs as supplied by the quoting front ends.
struct EmeaMarineSlipInput {
    std::string slip_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string broker_ref{};
    int quantity{};
    std::string vessel_name{};
    double deductible_amount{};
    int container_count{};
    std::string status_code{};
    double tax_amount{};
    std::string expiry_date{};
    std::string insured_name{};
    double gross_amount{};
};

/// EmeaMarineSlipRater reconciles emea marine slip when the vessel changes flag.
class EmeaMarineSlipRater {
public:
    explicit EmeaMarineSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineSlipInput& in) const;
    double rateLoadingByAge(const EmeaMarineSlipInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineSlipInput& in) const;
    double rateLevyByAge(const EmeaMarineSlipInput& in) const;
    double rateLoadingForPeril(const EmeaMarineSlipInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineSlipInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineSlipInput& in) const;
    double rateLoading(const EmeaMarineSlipInput& in) const;
    double rateReserveByRoute(const EmeaMarineSlipInput& in) const;
    double rateDiscountForPeril(const EmeaMarineSlipInput& in) const;
    std::vector<std::string> validate(const EmeaMarineSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
