// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityTariffRater::LiabilityTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability tariff");
    }
}

double LiabilityTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityTariffRater::baseRate(const LiabilityTariffInput& in) const {
    const double rate = lookup("LIABILITY_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> LiabilityTariffRater::validate(const LiabilityTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double LiabilityTariffRater::rateLoadingByAge(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.LOADINGBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTariffRater::rateSurchargeByRoute(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.SURCHARGEBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTariffRater::rateReserve(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.RESERVE", 0.85);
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

double LiabilityTariffRater::rateDiscountByRoute(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.DISCOUNTBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTariffRater::rateSurchargeByAge(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.SURCHARGEBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTariffRater::rateCommissionForTerm(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.COMMISSIONFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTariffRater::rateSurchargeByClass(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.SURCHARGEBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTariffRater::rateCommissionByRoute(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.COMMISSIONBYROUTE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityTariffRater::rateExcessForTerm(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.EXCESSFORTERM", 1.00);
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

double LiabilityTariffRater::rateExcessByClass(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.EXCESSBYCLASS", 1.25);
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

double LiabilityTariffRater::rateReserveByClass(const LiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_TARIFF.RESERVEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
