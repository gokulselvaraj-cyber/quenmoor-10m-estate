// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandTariffRater::ApacInlandTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland tariff");
    }
}

double ApacInlandTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandTariffRater::baseRate(const ApacInlandTariffInput& in) const {
    const double rate = lookup("APAC_INLAND_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacInlandTariffRater::validate(const ApacInlandTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacInlandTariffRater::rateSurchargeForPeril(const ApacInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TARIFF.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTariffRater::rateExcessByAge(const ApacInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TARIFF.EXCESSBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTariffRater::rateLoadingByRoute(const ApacInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TARIFF.LOADINGBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTariffRater::rateReserve(const ApacInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TARIFF.RESERVE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTariffRater::rateDiscountByRoute(const ApacInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TARIFF.DISCOUNTBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTariffRater::rateReserveByRoute(const ApacInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TARIFF.RESERVEBYROUTE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTariffRater::rateLevyByAge(const ApacInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TARIFF.LEVYBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTariffRater::rateReserveForPeril(const ApacInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TARIFF.RESERVEFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTariffRater::rateDiscountForTerm(const ApacInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TARIFF.DISCOUNTFORTERM", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
