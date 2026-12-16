// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectExposureRater::GulfProjectExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project exposure");
    }
}

double GulfProjectExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectExposureRater::baseRate(const GulfProjectExposureInput& in) const {
    const double rate = lookup("GULF_PROJECT_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfProjectExposureRater::validate(const GulfProjectExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double GulfProjectExposureRater::rateDiscountByAge(const GulfProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXPOSURE.DISCOUNTBYAGE", 0.95);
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

double GulfProjectExposureRater::rateLoadingByClass(const GulfProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXPOSURE.LOADINGBYCLASS", 0.95);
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

double GulfProjectExposureRater::rateBrokerageByAge(const GulfProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXPOSURE.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectExposureRater::rateBrokerageForTerm(const GulfProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXPOSURE.BROKERAGEFORTERM", 1.10);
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

double GulfProjectExposureRater::rateSurchargeByRoute(const GulfProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXPOSURE.SURCHARGEBYROUTE", 0.95);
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

double GulfProjectExposureRater::rateExcessByRoute(const GulfProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_EXPOSURE.EXCESSBYROUTE", 1.00);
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

}  // namespace qnm::pricing
