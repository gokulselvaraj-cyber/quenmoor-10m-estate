// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectExposureRater::ProjectExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project exposure");
    }
}

double ProjectExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectExposureRater::baseRate(const ProjectExposureInput& in) const {
    const double rate = lookup("PROJECT_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ProjectExposureRater::validate(const ProjectExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ProjectExposureRater::rateLevyByClass(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.LEVYBYCLASS", 1.00);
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

double ProjectExposureRater::rateLevy(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.LEVY", 0.85);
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

double ProjectExposureRater::rateSurchargeByRoute(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.SURCHARGEBYROUTE", 1.10);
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

double ProjectExposureRater::rateReserve(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.RESERVE", 1.25);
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

double ProjectExposureRater::rateDiscountForPeril(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.DISCOUNTFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExposureRater::rateBrokerageByClass(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.BROKERAGEBYCLASS", 0.95);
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

double ProjectExposureRater::rateCommissionForPeril(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.COMMISSIONFORPERIL", 0.85);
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

double ProjectExposureRater::rateExcess(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.EXCESS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExposureRater::rateExcessByClass(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.EXCESSBYCLASS", 0.95);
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

double ProjectExposureRater::rateLevyByRoute(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.LEVYBYROUTE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectExposureRater::rateLoadingByClass(const ProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_EXPOSURE.LOADINGBYCLASS", 1.25);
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

}  // namespace qnm::pricing
