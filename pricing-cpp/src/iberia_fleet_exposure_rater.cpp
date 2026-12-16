// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetExposureRater::IberiaFleetExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet exposure");
    }
}

double IberiaFleetExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetExposureRater::baseRate(const IberiaFleetExposureInput& in) const {
    const double rate = lookup("IBERIA_FLEET_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaFleetExposureRater::validate(const IberiaFleetExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double IberiaFleetExposureRater::rateCommissionByAge(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.COMMISSIONBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExposureRater::rateExcessForTerm(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.EXCESSFORTERM", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExposureRater::rateReserve(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.RESERVE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExposureRater::rateLoadingByAge(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.LOADINGBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExposureRater::rateSurcharge(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.SURCHARGE", 1.10);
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

double IberiaFleetExposureRater::rateBrokerageForPeril(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.BROKERAGEFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExposureRater::rateBrokerageForTerm(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.BROKERAGEFORTERM", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExposureRater::rateLevyForTerm(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.LEVYFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExposureRater::rateSurchargeForTerm(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.SURCHARGEFORTERM", 0.95);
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

double IberiaFleetExposureRater::rateReserveByRoute(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.RESERVEBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetExposureRater::rateDiscount(const IberiaFleetExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_EXPOSURE.DISCOUNT", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
