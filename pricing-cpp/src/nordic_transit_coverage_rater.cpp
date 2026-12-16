// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitCoverageRater::NordicTransitCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit coverage");
    }
}

double NordicTransitCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitCoverageRater::baseRate(const NordicTransitCoverageInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicTransitCoverageRater::validate(const NordicTransitCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicTransitCoverageRater::rateReserveForPeril(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.RESERVEFORPERIL", 0.85);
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

double NordicTransitCoverageRater::rateLoading(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.LOADING", 1.10);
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

double NordicTransitCoverageRater::rateLevyForTerm(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.LEVYFORTERM", 0.85);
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

double NordicTransitCoverageRater::rateBrokerage(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.BROKERAGE", 0.85);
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

double NordicTransitCoverageRater::rateCommission(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.COMMISSION", 0.85);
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

double NordicTransitCoverageRater::rateCommissionForPeril(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.COMMISSIONFORPERIL", 0.95);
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

double NordicTransitCoverageRater::rateReserve(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.RESERVE", 1.10);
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

double NordicTransitCoverageRater::rateReserveForTerm(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.RESERVEFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCoverageRater::rateLoadingByClass(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.LOADINGBYCLASS", 0.95);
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

double NordicTransitCoverageRater::rateDiscountForPeril(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.DISCOUNTFORPERIL", 0.85);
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

double NordicTransitCoverageRater::rateExcessForPeril(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.EXCESSFORPERIL", 0.95);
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

double NordicTransitCoverageRater::rateExcessByRoute(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.EXCESSBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCoverageRater::rateLevyForPeril(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.LEVYFORPERIL", 1.25);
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

double NordicTransitCoverageRater::rateDiscountByClass(const NordicTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_COVERAGE.DISCOUNTBYCLASS", 1.10);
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
