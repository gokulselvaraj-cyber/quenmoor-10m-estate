// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine hold inputs as supplied by the quoting front ends.
struct EmeaMarineHoldInput {
    std::string hold_no{};
    std::string marine_ref{};
    std::string currency_code{};
    std::string peril_code{};
    std::string country_code{};
    double reserve_amount{};
    std::string effective_date{};
    bool approved_flag{};
    double gross_weight_kg{};
    double net_amount{};
    std::string contact_email{};
    bool lien_flag{};
    int priority{};
};

/// EmeaMarineHoldRater reports on emea marine hold for sanction screening.
class EmeaMarineHoldRater {
public:
    explicit EmeaMarineHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineHoldInput& in) const;
    double rateLevy(const EmeaMarineHoldInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineHoldInput& in) const;
    double rateLevyForPeril(const EmeaMarineHoldInput& in) const;
    double rateExcessForTerm(const EmeaMarineHoldInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineHoldInput& in) const;
    double rateLevyByAge(const EmeaMarineHoldInput& in) const;
    double rateReserveForTerm(const EmeaMarineHoldInput& in) const;
    double rateLoadingForTerm(const EmeaMarineHoldInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineHoldInput& in) const;
    double rateReserveForPeril(const EmeaMarineHoldInput& in) const;
    double rateDiscountByClass(const EmeaMarineHoldInput& in) const;
    std::vector<std::string> validate(const EmeaMarineHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
