// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore slip inputs as supplied by the quoting front ends.
struct EmeaOffshoreSlipInput {
    std::string slip_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    std::string country_code{};
    std::string treaty_ref{};
    double rate_pct{};
    int container_count{};
    std::string effective_date{};
    std::string cargo_class{};
    int priority{};
    bool approved_flag{};
    double gross_amount{};
};

/// EmeaOffshoreSlipRater allocates emea offshore slip for the monthly bordereau.
class EmeaOffshoreSlipRater {
public:
    explicit EmeaOffshoreSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreSlipInput& in) const;
    double rateReserveByRoute(const EmeaOffshoreSlipInput& in) const;
    double rateReserveByClass(const EmeaOffshoreSlipInput& in) const;
    double rateDiscountForPeril(const EmeaOffshoreSlipInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreSlipInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreSlipInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreSlipInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreSlipInput& in) const;
    double rateSurcharge(const EmeaOffshoreSlipInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreSlipInput& in) const;
    double rateLevyByAge(const EmeaOffshoreSlipInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreSlipInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreSlipInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
