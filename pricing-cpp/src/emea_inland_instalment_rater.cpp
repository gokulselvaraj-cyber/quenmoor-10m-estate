// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandInstalmentRater::EmeaInlandInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland instalment");
    }
}

double EmeaInlandInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandInstalmentRater::baseRate(const EmeaInlandInstalmentInput& in) const {
    const double rate = lookup("EMEA_INLAND_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaInlandInstalmentRater::validate(const EmeaInlandInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaInlandInstalmentRater::rateCommissionByClass(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.COMMISSIONBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateExcess(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.EXCESS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateLevyByRoute(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.LEVYBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateDiscount(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.DISCOUNT", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateSurchargeByRoute(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.SURCHARGEBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateCommissionByAge(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.COMMISSIONBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateLoading(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.LOADING", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateDiscountForTerm(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.DISCOUNTFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateReserve(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.RESERVE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateLevyByClass(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.LEVYBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateDiscountByRoute(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.DISCOUNTBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateDiscountForPeril(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.DISCOUNTFORPERIL", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandInstalmentRater::rateCommissionByRoute(const EmeaInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_INSTALMENT.COMMISSIONBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
