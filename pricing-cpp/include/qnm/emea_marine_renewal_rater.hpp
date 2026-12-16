// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine renewal inputs as supplied by the quoting front ends.
struct EmeaMarineRenewalInput {
    std::string renewal_no{};
    std::string marine_ref{};
    int priority{};
    std::string updated_ts{};
    std::string settlement_date{};
    int line_count{};
    double rate_pct{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    double deductible_amount{};
};

/// EmeaMarineRenewalRater validates emea marine renewal for the nightly close.
class EmeaMarineRenewalRater {
public:
    explicit EmeaMarineRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineRenewalInput& in) const;
    double rateExcessForPeril(const EmeaMarineRenewalInput& in) const;
    double rateDiscountByRoute(const EmeaMarineRenewalInput& in) const;
    double rateLevy(const EmeaMarineRenewalInput& in) const;
    double rateCommissionForPeril(const EmeaMarineRenewalInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineRenewalInput& in) const;
    double rateLevyForTerm(const EmeaMarineRenewalInput& in) const;
    double rateExcessByAge(const EmeaMarineRenewalInput& in) const;
    double rateReserve(const EmeaMarineRenewalInput& in) const;
    double rateLevyForPeril(const EmeaMarineRenewalInput& in) const;
    double rateBrokerageByAge(const EmeaMarineRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaMarineRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
