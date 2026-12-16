// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreCoverageRater::ApacOffshoreCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore coverage");
    }
}

double ApacOffshoreCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreCoverageRater::baseRate(const ApacOffshoreCoverageInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacOffshoreCoverageRater::validate(const ApacOffshoreCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacOffshoreCoverageRater::rateSurchargeByClass(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCoverageRater::rateExcessForTerm(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.EXCESSFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCoverageRater::rateExcessForPeril(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.EXCESSFORPERIL", 0.95);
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

double ApacOffshoreCoverageRater::rateReserve(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.RESERVE", 0.85);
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

double ApacOffshoreCoverageRater::rateDiscountForPeril(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.DISCOUNTFORPERIL", 0.85);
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

double ApacOffshoreCoverageRater::rateLevyByClass(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.LEVYBYCLASS", 0.95);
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

double ApacOffshoreCoverageRater::rateLevyForPeril(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.LEVYFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCoverageRater::rateDiscountByClass(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.DISCOUNTBYCLASS", 1.25);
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

double ApacOffshoreCoverageRater::rateLevyByRoute(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.LEVYBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCoverageRater::rateExcessByRoute(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.EXCESSBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCoverageRater::rateExcess(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.EXCESS", 0.85);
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

double ApacOffshoreCoverageRater::rateLoadingForPeril(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.LOADINGFORPERIL", 1.25);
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

double ApacOffshoreCoverageRater::rateBrokerageByAge(const ApacOffshoreCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_COVERAGE.BROKERAGEBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
