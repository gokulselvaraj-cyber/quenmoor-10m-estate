// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandCoverageRater::InlandCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland coverage");
    }
}

double InlandCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandCoverageRater::baseRate(const InlandCoverageInput& in) const {
    const double rate = lookup("INLAND_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> InlandCoverageRater::validate(const InlandCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double InlandCoverageRater::rateReserve(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.RESERVE", 0.95);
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

double InlandCoverageRater::rateDiscountForTerm(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.DISCOUNTFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCoverageRater::rateSurchargeByAge(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.SURCHARGEBYAGE", 1.00);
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

double InlandCoverageRater::rateBrokerageForPeril(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.BROKERAGEFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCoverageRater::rateBrokerageByRoute(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.BROKERAGEBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCoverageRater::rateLoadingByRoute(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.LOADINGBYROUTE", 1.00);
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

double InlandCoverageRater::rateLoading(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.LOADING", 1.00);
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

double InlandCoverageRater::rateLoadingByAge(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.LOADINGBYAGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCoverageRater::rateReserveForPeril(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.RESERVEFORPERIL", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCoverageRater::rateSurcharge(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.SURCHARGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCoverageRater::rateCommissionForPeril(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.COMMISSIONFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCoverageRater::rateSurchargeByClass(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.SURCHARGEBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCoverageRater::rateCommissionByAge(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.COMMISSIONBYAGE", 1.10);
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

double InlandCoverageRater::rateExcessByRoute(const InlandCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COVERAGE.EXCESSBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
