// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineBordereauRater::EmeaMarineBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine bordereau");
    }
}

double EmeaMarineBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineBordereauRater::baseRate(const EmeaMarineBordereauInput& in) const {
    const double rate = lookup("EMEA_MARINE_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaMarineBordereauRater::validate(const EmeaMarineBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaMarineBordereauRater::rateLoadingForTerm(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.LOADINGFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateSurchargeByAge(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.SURCHARGEBYAGE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateExcessByRoute(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.EXCESSBYROUTE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateLoadingForPeril(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.LOADINGFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateReserveByClass(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.RESERVEBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateSurchargeForPeril(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateSurchargeForTerm(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.SURCHARGEFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateCommissionByAge(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.COMMISSIONBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateBrokerage(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.BROKERAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateBrokerageByClass(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.BROKERAGEBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateExcessForPeril(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.EXCESSFORPERIL", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBordereauRater::rateCommissionByClass(const EmeaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BORDEREAU.COMMISSIONBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
