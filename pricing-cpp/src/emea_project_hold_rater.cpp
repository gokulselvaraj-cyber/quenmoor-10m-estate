// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectHoldRater::EmeaProjectHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project hold");
    }
}

double EmeaProjectHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectHoldRater::baseRate(const EmeaProjectHoldInput& in) const {
    const double rate = lookup("EMEA_PROJECT_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> EmeaProjectHoldRater::validate(const EmeaProjectHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaProjectHoldRater::rateLevyForTerm(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.LEVYFORTERM", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectHoldRater::rateSurchargeByAge(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.SURCHARGEBYAGE", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectHoldRater::rateExcessByRoute(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.EXCESSBYROUTE", 1.00);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectHoldRater::rateExcessByClass(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.EXCESSBYCLASS", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectHoldRater::rateLevyByClass(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.LEVYBYCLASS", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectHoldRater::rateLoadingForPeril(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.LOADINGFORPERIL", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectHoldRater::rateSurchargeForPeril(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.SURCHARGEFORPERIL", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectHoldRater::rateDiscountForTerm(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.DISCOUNTFORTERM", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectHoldRater::rateBrokerage(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.BROKERAGE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectHoldRater::rateLoadingForTerm(const EmeaProjectHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_HOLD.LOADINGFORTERM", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
