// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandExposureRater::ApacInlandExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland exposure");
    }
}

double ApacInlandExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandExposureRater::baseRate(const ApacInlandExposureInput& in) const {
    const double rate = lookup("APAC_INLAND_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacInlandExposureRater::validate(const ApacInlandExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacInlandExposureRater::rateLevyByAge(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.LEVYBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExposureRater::rateLevyForTerm(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.LEVYFORTERM", 1.00);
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

double ApacInlandExposureRater::rateReserveByRoute(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.RESERVEBYROUTE", 0.95);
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

double ApacInlandExposureRater::rateDiscountByClass(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.DISCOUNTBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExposureRater::rateExcessForPeril(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.EXCESSFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExposureRater::rateDiscountForPeril(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExposureRater::rateSurchargeByRoute(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExposureRater::rateExcessByClass(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.EXCESSBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExposureRater::rateDiscountForTerm(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.DISCOUNTFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExposureRater::rateSurchargeByClass(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExposureRater::rateLevyForPeril(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.LEVYFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandExposureRater::rateLevy(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.LEVY", 1.25);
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

double ApacInlandExposureRater::rateLoadingByClass(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.LOADINGBYCLASS", 1.10);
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

double ApacInlandExposureRater::rateCommissionByClass(const ApacInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_EXPOSURE.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
