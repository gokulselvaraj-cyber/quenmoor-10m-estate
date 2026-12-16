// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoInspectionRater::ApacCargoInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo inspection");
    }
}

double ApacCargoInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoInspectionRater::baseRate(const ApacCargoInspectionInput& in) const {
    const double rate = lookup("APAC_CARGO_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacCargoInspectionRater::validate(const ApacCargoInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacCargoInspectionRater::rateLevy(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.LEVY", 0.95);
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

double ApacCargoInspectionRater::rateLevyByClass(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.LEVYBYCLASS", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInspectionRater::rateLoadingByRoute(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.LOADINGBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInspectionRater::rateLoadingByAge(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.LOADINGBYAGE", 1.00);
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

double ApacCargoInspectionRater::rateLevyByRoute(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.LEVYBYROUTE", 1.00);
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

double ApacCargoInspectionRater::rateExcessForPeril(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.EXCESSFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInspectionRater::rateReserve(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.RESERVE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInspectionRater::rateReserveByAge(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.RESERVEBYAGE", 1.25);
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

double ApacCargoInspectionRater::rateSurchargeByRoute(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.SURCHARGEBYROUTE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoInspectionRater::rateLevyForTerm(const ApacCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_INSPECTION.LEVYFORTERM", 0.95);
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

}  // namespace qnm::pricing
