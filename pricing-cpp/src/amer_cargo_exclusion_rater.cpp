// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_exclusion_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoExclusionRater::AmerCargoExclusionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo exclusion");
    }
}

double AmerCargoExclusionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoExclusionRater::baseRate(const AmerCargoExclusionInput& in) const {
    const double rate = lookup("AMER_CARGO_EXCLUSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerCargoExclusionRater::validate(const AmerCargoExclusionInput& in) const {
    std::vector<std::string> problems;
    if (in.exclusion_no.empty()) problems.emplace_back("exclusion no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerCargoExclusionRater::rateBrokerageByClass(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.BROKERAGEBYCLASS", 1.10);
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

double AmerCargoExclusionRater::rateExcessByRoute(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.EXCESSBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExclusionRater::rateLoadingByAge(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.LOADINGBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExclusionRater::rateLevyByAge(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.LEVYBYAGE", 1.00);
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

double AmerCargoExclusionRater::rateReserveForTerm(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.RESERVEFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExclusionRater::rateExcessByClass(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.EXCESSBYCLASS", 1.00);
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

double AmerCargoExclusionRater::rateReserveByAge(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.RESERVEBYAGE", 0.95);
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

double AmerCargoExclusionRater::rateBrokerageByRoute(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.BROKERAGEBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExclusionRater::rateLoadingByRoute(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.LOADINGBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExclusionRater::rateBrokerage(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.BROKERAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExclusionRater::rateReserveForPeril(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoExclusionRater::rateLoadingByClass(const AmerCargoExclusionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_EXCLUSION.LOADINGBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
