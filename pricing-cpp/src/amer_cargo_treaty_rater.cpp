// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoTreatyRater::AmerCargoTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo treaty");
    }
}

double AmerCargoTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoTreatyRater::baseRate(const AmerCargoTreatyInput& in) const {
    const double rate = lookup("AMER_CARGO_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerCargoTreatyRater::validate(const AmerCargoTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerCargoTreatyRater::rateCommissionForPeril(const AmerCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TREATY.COMMISSIONFORPERIL", 0.85);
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

double AmerCargoTreatyRater::rateReserveForTerm(const AmerCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TREATY.RESERVEFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTreatyRater::rateSurchargeForPeril(const AmerCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TREATY.SURCHARGEFORPERIL", 0.85);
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

double AmerCargoTreatyRater::rateLevyByClass(const AmerCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TREATY.LEVYBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTreatyRater::rateCommissionForTerm(const AmerCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TREATY.COMMISSIONFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTreatyRater::rateDiscountByRoute(const AmerCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TREATY.DISCOUNTBYROUTE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTreatyRater::rateExcessForTerm(const AmerCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TREATY.EXCESSFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTreatyRater::rateDiscountForPeril(const AmerCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TREATY.DISCOUNTFORPERIL", 0.85);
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

double AmerCargoTreatyRater::rateBrokerageByClass(const AmerCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TREATY.BROKERAGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
