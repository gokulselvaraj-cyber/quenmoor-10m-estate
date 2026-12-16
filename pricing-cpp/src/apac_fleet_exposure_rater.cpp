// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetExposureRater::ApacFleetExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet exposure");
    }
}

double ApacFleetExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetExposureRater::baseRate(const ApacFleetExposureInput& in) const {
    const double rate = lookup("APAC_FLEET_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacFleetExposureRater::validate(const ApacFleetExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacFleetExposureRater::rateDiscountByAge(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.DISCOUNTBYAGE", 1.10);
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

double ApacFleetExposureRater::rateReserveForTerm(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.RESERVEFORTERM", 1.00);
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

double ApacFleetExposureRater::rateCommissionByClass(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.COMMISSIONBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExposureRater::rateSurchargeByAge(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.SURCHARGEBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExposureRater::rateSurchargeForTerm(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.SURCHARGEFORTERM", 0.85);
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

double ApacFleetExposureRater::rateLoadingByClass(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.LOADINGBYCLASS", 0.95);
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

double ApacFleetExposureRater::rateBrokerageByClass(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.BROKERAGEBYCLASS", 0.85);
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

double ApacFleetExposureRater::rateBrokerageForPeril(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.BROKERAGEFORPERIL", 1.10);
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

double ApacFleetExposureRater::rateLevyByAge(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.LEVYBYAGE", 0.95);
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

double ApacFleetExposureRater::rateDiscount(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.DISCOUNT", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExposureRater::rateDiscountForPeril(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.DISCOUNTFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetExposureRater::rateReserveByAge(const ApacFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_EXPOSURE.RESERVEBYAGE", 0.95);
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

}  // namespace qnm::pricing
