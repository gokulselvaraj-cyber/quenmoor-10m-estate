// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityExposureRater::LiabilityExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability exposure");
    }
}

double LiabilityExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityExposureRater::baseRate(const LiabilityExposureInput& in) const {
    const double rate = lookup("LIABILITY_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> LiabilityExposureRater::validate(const LiabilityExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double LiabilityExposureRater::rateDiscountByAge(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.DISCOUNTBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExposureRater::rateLevyByRoute(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.LEVYBYROUTE", 0.95);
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

double LiabilityExposureRater::rateExcessForTerm(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.EXCESSFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExposureRater::rateBrokerageByClass(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.BROKERAGEBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExposureRater::rateLevyForTerm(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.LEVYFORTERM", 0.95);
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

double LiabilityExposureRater::rateBrokerageForTerm(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.BROKERAGEFORTERM", 0.95);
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

double LiabilityExposureRater::rateLoadingByRoute(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.LOADINGBYROUTE", 1.25);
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

double LiabilityExposureRater::rateExcessByRoute(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.EXCESSBYROUTE", 1.00);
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

double LiabilityExposureRater::rateExcess(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.EXCESS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExposureRater::rateSurchargeByAge(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.SURCHARGEBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExposureRater::rateDiscountByRoute(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.DISCOUNTBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExposureRater::rateReserveByClass(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.RESERVEBYCLASS", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityExposureRater::rateBrokerageByAge(const LiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_EXPOSURE.BROKERAGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
