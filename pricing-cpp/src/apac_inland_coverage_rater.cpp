// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandCoverageRater::ApacInlandCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland coverage");
    }
}

double ApacInlandCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandCoverageRater::baseRate(const ApacInlandCoverageInput& in) const {
    const double rate = lookup("APAC_INLAND_COVERAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacInlandCoverageRater::validate(const ApacInlandCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacInlandCoverageRater::rateCommissionForTerm(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.COMMISSIONFORTERM", 0.95);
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

double ApacInlandCoverageRater::rateExcessByClass(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.EXCESSBYCLASS", 1.00);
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

double ApacInlandCoverageRater::rateSurchargeByClass(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.SURCHARGEBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCoverageRater::rateDiscountForPeril(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.DISCOUNTFORPERIL", 1.25);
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

double ApacInlandCoverageRater::rateSurchargeByRoute(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.SURCHARGEBYROUTE", 1.10);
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

double ApacInlandCoverageRater::rateLoadingForTerm(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.LOADINGFORTERM", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCoverageRater::rateDiscount(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.DISCOUNT", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCoverageRater::rateBrokerage(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.BROKERAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCoverageRater::rateBrokerageForTerm(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.BROKERAGEFORTERM", 0.95);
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

double ApacInlandCoverageRater::rateLevyByClass(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.LEVYBYCLASS", 0.85);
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

double ApacInlandCoverageRater::rateExcessForTerm(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.EXCESSFORTERM", 0.85);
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

double ApacInlandCoverageRater::rateReserveByClass(const ApacInlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COVERAGE.RESERVEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
