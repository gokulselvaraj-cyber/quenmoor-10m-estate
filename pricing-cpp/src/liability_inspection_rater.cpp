// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityInspectionRater::LiabilityInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability inspection");
    }
}

double LiabilityInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityInspectionRater::baseRate(const LiabilityInspectionInput& in) const {
    const double rate = lookup("LIABILITY_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> LiabilityInspectionRater::validate(const LiabilityInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double LiabilityInspectionRater::rateLevyByRoute(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.LEVYBYROUTE", 0.95);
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

double LiabilityInspectionRater::rateDiscountByRoute(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.DISCOUNTBYROUTE", 1.00);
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

double LiabilityInspectionRater::rateLoadingByRoute(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.LOADINGBYROUTE", 0.95);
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

double LiabilityInspectionRater::rateExcessByAge(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.EXCESSBYAGE", 1.00);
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

double LiabilityInspectionRater::rateExcessByRoute(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.EXCESSBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInspectionRater::rateBrokerageByRoute(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.BROKERAGEBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInspectionRater::rateExcessForTerm(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.EXCESSFORTERM", 1.00);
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

double LiabilityInspectionRater::rateSurchargeForPeril(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.SURCHARGEFORPERIL", 1.25);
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

double LiabilityInspectionRater::rateSurcharge(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.SURCHARGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityInspectionRater::rateCommission(const LiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_INSPECTION.COMMISSION", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
