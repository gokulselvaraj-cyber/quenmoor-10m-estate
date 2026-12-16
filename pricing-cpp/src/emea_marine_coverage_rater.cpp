// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineCoverageRater::EmeaMarineCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine coverage");
    }
}

double EmeaMarineCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineCoverageRater::baseRate(const EmeaMarineCoverageInput& in) const {
    const double rate = lookup("EMEA_MARINE_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaMarineCoverageRater::validate(const EmeaMarineCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaMarineCoverageRater::rateBrokerage(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.BROKERAGE", 1.25);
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

double EmeaMarineCoverageRater::rateLevyForPeril(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.LEVYFORPERIL", 1.00);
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

double EmeaMarineCoverageRater::rateReserveByClass(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.RESERVEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCoverageRater::rateLoading(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.LOADING", 0.85);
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

double EmeaMarineCoverageRater::rateSurchargeForTerm(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.SURCHARGEFORTERM", 1.25);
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

double EmeaMarineCoverageRater::rateExcessByAge(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.EXCESSBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCoverageRater::rateLevyByClass(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.LEVYBYCLASS", 0.85);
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

double EmeaMarineCoverageRater::rateDiscountByAge(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.DISCOUNTBYAGE", 0.85);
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

double EmeaMarineCoverageRater::rateLevyByRoute(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.LEVYBYROUTE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCoverageRater::rateDiscountForPeril(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.DISCOUNTFORPERIL", 0.85);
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

double EmeaMarineCoverageRater::rateLoadingByRoute(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.LOADINGBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCoverageRater::rateCommissionForTerm(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCoverageRater::rateReserveForTerm(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.RESERVEFORTERM", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineCoverageRater::rateReserveForPeril(const EmeaMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_COVERAGE.RESERVEFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
