// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectExposureRater::IberiaProjectExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project exposure");
    }
}

double IberiaProjectExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectExposureRater::baseRate(const IberiaProjectExposureInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaProjectExposureRater::validate(const IberiaProjectExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaProjectExposureRater::rateDiscountForTerm(const IberiaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXPOSURE.DISCOUNTFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExposureRater::rateDiscountByRoute(const IberiaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXPOSURE.DISCOUNTBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExposureRater::rateSurchargeByAge(const IberiaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXPOSURE.SURCHARGEBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExposureRater::rateExcessByAge(const IberiaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXPOSURE.EXCESSBYAGE", 1.25);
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

double IberiaProjectExposureRater::rateReserveByRoute(const IberiaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXPOSURE.RESERVEBYROUTE", 1.25);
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

double IberiaProjectExposureRater::rateBrokerageForPeril(const IberiaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXPOSURE.BROKERAGEFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectExposureRater::rateCommission(const IberiaProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_EXPOSURE.COMMISSION", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
