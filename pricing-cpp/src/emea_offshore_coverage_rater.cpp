// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreCoverageRater::EmeaOffshoreCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore coverage");
    }
}

double EmeaOffshoreCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreCoverageRater::baseRate(const EmeaOffshoreCoverageInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_COVERAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaOffshoreCoverageRater::validate(const EmeaOffshoreCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaOffshoreCoverageRater::rateBrokerage(const EmeaOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_COVERAGE.BROKERAGE", 1.00);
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

double EmeaOffshoreCoverageRater::rateCommissionForPeril(const EmeaOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_COVERAGE.COMMISSIONFORPERIL", 1.25);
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

double EmeaOffshoreCoverageRater::rateDiscountByClass(const EmeaOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_COVERAGE.DISCOUNTBYCLASS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCoverageRater::rateCommission(const EmeaOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_COVERAGE.COMMISSION", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCoverageRater::rateReserveForPeril(const EmeaOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_COVERAGE.RESERVEFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCoverageRater::rateLevyForPeril(const EmeaOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_COVERAGE.LEVYFORPERIL", 1.10);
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

double EmeaOffshoreCoverageRater::rateBrokerageByRoute(const EmeaOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_COVERAGE.BROKERAGEBYROUTE", 0.85);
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

double EmeaOffshoreCoverageRater::rateBrokerageByAge(const EmeaOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_COVERAGE.BROKERAGEBYAGE", 1.25);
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

double EmeaOffshoreCoverageRater::rateExcessByAge(const EmeaOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_COVERAGE.EXCESSBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
