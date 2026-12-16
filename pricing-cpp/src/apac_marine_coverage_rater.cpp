// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineCoverageRater::ApacMarineCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine coverage");
    }
}

double ApacMarineCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineCoverageRater::baseRate(const ApacMarineCoverageInput& in) const {
    const double rate = lookup("APAC_MARINE_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacMarineCoverageRater::validate(const ApacMarineCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacMarineCoverageRater::rateLevyByRoute(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.LEVYBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCoverageRater::rateExcessForTerm(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.EXCESSFORTERM", 1.25);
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

double ApacMarineCoverageRater::rateReserveByAge(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.RESERVEBYAGE", 0.85);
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

double ApacMarineCoverageRater::rateExcessByAge(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.EXCESSBYAGE", 1.10);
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

double ApacMarineCoverageRater::rateReserve(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.RESERVE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCoverageRater::rateExcess(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.EXCESS", 0.85);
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

double ApacMarineCoverageRater::rateDiscountForPeril(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.DISCOUNTFORPERIL", 1.00);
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

double ApacMarineCoverageRater::rateBrokerageByAge(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.BROKERAGEBYAGE", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCoverageRater::rateExcessByRoute(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.EXCESSBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCoverageRater::rateLoadingForTerm(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.LOADINGFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCoverageRater::rateReserveForPeril(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.RESERVEFORPERIL", 0.95);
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

double ApacMarineCoverageRater::rateLoadingByAge(const ApacMarineCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COVERAGE.LOADINGBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
