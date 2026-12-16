// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoTariffRater::EmeaCargoTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo tariff");
    }
}

double EmeaCargoTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoTariffRater::baseRate(const EmeaCargoTariffInput& in) const {
    const double rate = lookup("EMEA_CARGO_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaCargoTariffRater::validate(const EmeaCargoTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaCargoTariffRater::rateDiscountByAge(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.DISCOUNTBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateLevyForTerm(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.LEVYFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateSurchargeByClass(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.SURCHARGEBYCLASS", 1.00);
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

double EmeaCargoTariffRater::rateBrokerageByAge(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.BROKERAGEBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateLoadingByRoute(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.LOADINGBYROUTE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateLoadingForTerm(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.LOADINGFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateReserveForTerm(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.RESERVEFORTERM", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateBrokerageForPeril(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.BROKERAGEFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateLevyForPeril(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.LEVYFORPERIL", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateSurcharge(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.SURCHARGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateExcessForPeril(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.EXCESSFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoTariffRater::rateReserveByClass(const EmeaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_TARIFF.RESERVEBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
