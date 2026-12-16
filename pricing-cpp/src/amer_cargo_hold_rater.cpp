// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoHoldRater::AmerCargoHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo hold");
    }
}

double AmerCargoHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoHoldRater::baseRate(const AmerCargoHoldInput& in) const {
    const double rate = lookup("AMER_CARGO_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerCargoHoldRater::validate(const AmerCargoHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerCargoHoldRater::rateCommissionByClass(const AmerCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_HOLD.COMMISSIONBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoHoldRater::rateLevyForPeril(const AmerCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_HOLD.LEVYFORPERIL", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoHoldRater::rateLevyByClass(const AmerCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_HOLD.LEVYBYCLASS", 1.25);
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

double AmerCargoHoldRater::rateLevyByRoute(const AmerCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_HOLD.LEVYBYROUTE", 0.85);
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

double AmerCargoHoldRater::rateCommissionByRoute(const AmerCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_HOLD.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoHoldRater::rateCommissionForTerm(const AmerCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_HOLD.COMMISSIONFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoHoldRater::rateDiscountForTerm(const AmerCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_HOLD.DISCOUNTFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoHoldRater::rateSurcharge(const AmerCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_HOLD.SURCHARGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoHoldRater::rateExcessForPeril(const AmerCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_HOLD.EXCESSFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
