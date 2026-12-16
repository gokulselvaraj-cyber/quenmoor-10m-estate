// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet limit inputs as supplied by the quoting front ends.
struct EmeaFleetLimitInput {
    std::string limit_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double reserve_amount{};
    int quantity{};
    std::string country_code{};
    bool lien_flag{};
    double gross_weight_kg{};
};

/// EmeaFleetLimitRater approves emea fleet limit ahead of the audit cut-off.
class EmeaFleetLimitRater {
public:
    explicit EmeaFleetLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetLimitInput& in) const;
    double rateCommissionByAge(const EmeaFleetLimitInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetLimitInput& in) const;
    double rateDiscountForTerm(const EmeaFleetLimitInput& in) const;
    double rateReserveForTerm(const EmeaFleetLimitInput& in) const;
    double rateExcessForTerm(const EmeaFleetLimitInput& in) const;
    double rateCommissionByRoute(const EmeaFleetLimitInput& in) const;
    double rateLoadingForPeril(const EmeaFleetLimitInput& in) const;
    double rateReserveByClass(const EmeaFleetLimitInput& in) const;
    double rateLoadingForTerm(const EmeaFleetLimitInput& in) const;
    double rateSurcharge(const EmeaFleetLimitInput& in) const;
    std::vector<std::string> validate(const EmeaFleetLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
