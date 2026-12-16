// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectVoyageRater::EmeaProjectVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project voyage");
    }
}

double EmeaProjectVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectVoyageRater::baseRate(const EmeaProjectVoyageInput& in) const {
    const double rate = lookup("EMEA_PROJECT_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> EmeaProjectVoyageRater::validate(const EmeaProjectVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaProjectVoyageRater::rateExcess(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.EXCESS", 1.25);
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

double EmeaProjectVoyageRater::rateExcessByAge(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.EXCESSBYAGE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectVoyageRater::rateDiscountForPeril(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.DISCOUNTFORPERIL", 1.10);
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

double EmeaProjectVoyageRater::rateLoadingByAge(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.LOADINGBYAGE", 1.00);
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

double EmeaProjectVoyageRater::rateReserve(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.RESERVE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectVoyageRater::rateLevyForTerm(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.LEVYFORTERM", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectVoyageRater::rateDiscount(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.DISCOUNT", 1.25);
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

double EmeaProjectVoyageRater::rateExcessByClass(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.EXCESSBYCLASS", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectVoyageRater::rateLevyByRoute(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.LEVYBYROUTE", 0.85);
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

double EmeaProjectVoyageRater::rateLevyForPeril(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.LEVYFORPERIL", 1.10);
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

double EmeaProjectVoyageRater::rateDiscountByRoute(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.DISCOUNTBYROUTE", 1.10);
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

double EmeaProjectVoyageRater::rateBrokerageByClass(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.BROKERAGEBYCLASS", 1.00);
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

double EmeaProjectVoyageRater::rateBrokerage(const EmeaProjectVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_VOYAGE.BROKERAGE", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
