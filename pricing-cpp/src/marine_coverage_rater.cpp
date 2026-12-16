// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineCoverageRater::MarineCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine coverage");
    }
}

double MarineCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineCoverageRater::baseRate(const MarineCoverageInput& in) const {
    const double rate = lookup("MARINE_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> MarineCoverageRater::validate(const MarineCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double MarineCoverageRater::rateCommissionByClass(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.COMMISSIONBYCLASS", 0.95);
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

double MarineCoverageRater::rateBrokerageByAge(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.BROKERAGEBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateLevyForTerm(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.LEVYFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateBrokerageByRoute(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.BROKERAGEBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateExcessByClass(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.EXCESSBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateLoadingByAge(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.LOADINGBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateSurchargeByClass(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.SURCHARGEBYCLASS", 0.95);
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

double MarineCoverageRater::rateCommission(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.COMMISSION", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateBrokerageForTerm(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.BROKERAGEFORTERM", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateLoadingByClass(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.LOADINGBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateReserveForTerm(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.RESERVEFORTERM", 0.85);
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

double MarineCoverageRater::rateCommissionForTerm(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.COMMISSIONFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateSurchargeByAge(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.SURCHARGEBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCoverageRater::rateLevyByClass(const MarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_COVERAGE.LEVYBYCLASS", 0.85);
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
