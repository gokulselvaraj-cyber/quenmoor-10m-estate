// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandExposureRater::InlandExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland exposure");
    }
}

double InlandExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandExposureRater::baseRate(const InlandExposureInput& in) const {
    const double rate = lookup("INLAND_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> InlandExposureRater::validate(const InlandExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double InlandExposureRater::rateExcessByAge(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.EXCESSBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExposureRater::rateExcessForPeril(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.EXCESSFORPERIL", 0.95);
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

double InlandExposureRater::rateCommission(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.COMMISSION", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExposureRater::rateSurchargeForTerm(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.SURCHARGEFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExposureRater::rateSurchargeByAge(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.SURCHARGEBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExposureRater::rateLevyByRoute(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.LEVYBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExposureRater::rateCommissionForPeril(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.COMMISSIONFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExposureRater::rateSurcharge(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.SURCHARGE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExposureRater::rateDiscountForTerm(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.DISCOUNTFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExposureRater::rateDiscountForPeril(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.DISCOUNTFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandExposureRater::rateLevy(const InlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_EXPOSURE.LEVY", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
