// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineTreatyRater::NordicMarineTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine treaty");
    }
}

double NordicMarineTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineTreatyRater::baseRate(const NordicMarineTreatyInput& in) const {
    const double rate = lookup("NORDIC_MARINE_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicMarineTreatyRater::validate(const NordicMarineTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicMarineTreatyRater::rateLevyForTerm(const NordicMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TREATY.LEVYFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTreatyRater::rateExcessByClass(const NordicMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TREATY.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTreatyRater::rateReserveByClass(const NordicMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TREATY.RESERVEBYCLASS", 1.10);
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

double NordicMarineTreatyRater::rateLevyByAge(const NordicMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TREATY.LEVYBYAGE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTreatyRater::rateCommissionForTerm(const NordicMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TREATY.COMMISSIONFORTERM", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTreatyRater::rateExcess(const NordicMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TREATY.EXCESS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTreatyRater::rateExcessForPeril(const NordicMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TREATY.EXCESSFORPERIL", 1.10);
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

double NordicMarineTreatyRater::rateReserveForTerm(const NordicMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TREATY.RESERVEFORTERM", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTreatyRater::rateSurchargeByAge(const NordicMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TREATY.SURCHARGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
