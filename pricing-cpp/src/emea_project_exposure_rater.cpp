// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectExposureRater::EmeaProjectExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project exposure");
    }
}

double EmeaProjectExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectExposureRater::baseRate(const EmeaProjectExposureInput& in) const {
    const double rate = lookup("EMEA_PROJECT_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaProjectExposureRater::validate(const EmeaProjectExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaProjectExposureRater::rateCommissionByAge(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.COMMISSIONBYAGE", 1.10);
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

double EmeaProjectExposureRater::rateReserveByClass(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.RESERVEBYCLASS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExposureRater::rateLoadingByRoute(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.LOADINGBYROUTE", 1.00);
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

double EmeaProjectExposureRater::rateLoading(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.LOADING", 1.10);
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

double EmeaProjectExposureRater::rateReserveByRoute(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.RESERVEBYROUTE", 0.85);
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

double EmeaProjectExposureRater::rateBrokerageByRoute(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.BROKERAGEBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExposureRater::rateExcessForTerm(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.EXCESSFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExposureRater::rateExcessForPeril(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.EXCESSFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExposureRater::rateDiscountForPeril(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.DISCOUNTFORPERIL", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExposureRater::rateCommissionByClass(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.COMMISSIONBYCLASS", 1.00);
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

double EmeaProjectExposureRater::rateLoadingByClass(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.LOADINGBYCLASS", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExposureRater::rateSurchargeForTerm(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.SURCHARGEFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectExposureRater::rateSurchargeByRoute(const EmeaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_EXPOSURE.SURCHARGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
