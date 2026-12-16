// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoTreatyRater::CargoTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo treaty");
    }
}

double CargoTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoTreatyRater::baseRate(const CargoTreatyInput& in) const {
    const double rate = lookup("CARGO_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> CargoTreatyRater::validate(const CargoTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double CargoTreatyRater::rateLevyForTerm(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.LEVYFORTERM", 1.10);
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

double CargoTreatyRater::rateSurchargeForPeril(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.SURCHARGEFORPERIL", 0.85);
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

double CargoTreatyRater::rateBrokerageByClass(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.BROKERAGEBYCLASS", 0.95);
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

double CargoTreatyRater::rateLoadingForTerm(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTreatyRater::rateLevyByAge(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.LEVYBYAGE", 1.25);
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

double CargoTreatyRater::rateLevyByClass(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTreatyRater::rateLevy(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.LEVY", 0.85);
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

double CargoTreatyRater::rateBrokerage(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.BROKERAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTreatyRater::rateDiscountByAge(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.DISCOUNTBYAGE", 1.00);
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

double CargoTreatyRater::rateCommissionForTerm(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.COMMISSIONFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTreatyRater::rateDiscountForPeril(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.DISCOUNTFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTreatyRater::rateReserveForTerm(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.RESERVEFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoTreatyRater::rateSurchargeByClass(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.SURCHARGEBYCLASS", 0.95);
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

double CargoTreatyRater::rateBrokerageByAge(const CargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_TREATY.BROKERAGEBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
