// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoTreatyRater::IberiaCargoTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo treaty");
    }
}

double IberiaCargoTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoTreatyRater::baseRate(const IberiaCargoTreatyInput& in) const {
    const double rate = lookup("IBERIA_CARGO_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaCargoTreatyRater::validate(const IberiaCargoTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaCargoTreatyRater::rateSurchargeForPeril(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.SURCHARGEFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTreatyRater::rateLevyByClass(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.LEVYBYCLASS", 1.00);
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

double IberiaCargoTreatyRater::rateSurchargeForTerm(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.SURCHARGEFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTreatyRater::rateLoadingByRoute(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.LOADINGBYROUTE", 0.95);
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

double IberiaCargoTreatyRater::rateLevyByRoute(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTreatyRater::rateLoadingForTerm(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.LOADINGFORTERM", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTreatyRater::rateExcess(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.EXCESS", 0.85);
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

double IberiaCargoTreatyRater::rateDiscountByClass(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.DISCOUNTBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTreatyRater::rateBrokerage(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.BROKERAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTreatyRater::rateDiscountForPeril(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.DISCOUNTFORPERIL", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTreatyRater::rateCommissionByAge(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.COMMISSIONBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTreatyRater::rateCommissionByRoute(const IberiaCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TREATY.COMMISSIONBYROUTE", 0.95);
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

}  // namespace qnm::pricing
