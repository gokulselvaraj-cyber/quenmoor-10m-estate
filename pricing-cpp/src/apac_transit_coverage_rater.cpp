// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitCoverageRater::ApacTransitCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit coverage");
    }
}

double ApacTransitCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitCoverageRater::baseRate(const ApacTransitCoverageInput& in) const {
    const double rate = lookup("APAC_TRANSIT_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacTransitCoverageRater::validate(const ApacTransitCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacTransitCoverageRater::rateExcessByRoute(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.EXCESSBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCoverageRater::rateSurchargeForPeril(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.SURCHARGEFORPERIL", 0.95);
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

double ApacTransitCoverageRater::rateCommissionByAge(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCoverageRater::rateCommissionForPeril(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.COMMISSIONFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCoverageRater::rateLoadingForTerm(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.LOADINGFORTERM", 1.10);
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

double ApacTransitCoverageRater::rateSurchargeByAge(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.SURCHARGEBYAGE", 0.85);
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

double ApacTransitCoverageRater::rateLoading(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.LOADING", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCoverageRater::rateDiscount(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.DISCOUNT", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCoverageRater::rateLevyForPeril(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.LEVYFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCoverageRater::rateReserve(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.RESERVE", 1.00);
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

double ApacTransitCoverageRater::rateReserveByRoute(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.RESERVEBYROUTE", 0.85);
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

double ApacTransitCoverageRater::rateReserveForTerm(const ApacTransitCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_COVERAGE.RESERVEFORTERM", 0.85);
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
