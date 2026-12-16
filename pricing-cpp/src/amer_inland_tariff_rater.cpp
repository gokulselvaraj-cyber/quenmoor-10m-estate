// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandTariffRater::AmerInlandTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland tariff");
    }
}

double AmerInlandTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandTariffRater::baseRate(const AmerInlandTariffInput& in) const {
    const double rate = lookup("AMER_INLAND_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerInlandTariffRater::validate(const AmerInlandTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerInlandTariffRater::rateLevyByClass(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.LEVYBYCLASS", 1.00);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateDiscountByRoute(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.DISCOUNTBYROUTE", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateBrokerageForTerm(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.BROKERAGEFORTERM", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateCommissionForPeril(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.COMMISSIONFORPERIL", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateLoading(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.LOADING", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateSurchargeByClass(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.SURCHARGEBYCLASS", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateSurchargeByRoute(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.SURCHARGEBYROUTE", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateLoadingByRoute(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.LOADINGBYROUTE", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateSurcharge(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.SURCHARGE", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateBrokerageForPeril(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.BROKERAGEFORPERIL", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateBrokerageByClass(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.BROKERAGEBYCLASS", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateLevyForPeril(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.LEVYFORPERIL", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandTariffRater::rateReserveByClass(const AmerInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_TARIFF.RESERVEBYCLASS", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
