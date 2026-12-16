// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoTariffRater::NordicCargoTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo tariff");
    }
}

double NordicCargoTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoTariffRater::baseRate(const NordicCargoTariffInput& in) const {
    const double rate = lookup("NORDIC_CARGO_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicCargoTariffRater::validate(const NordicCargoTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicCargoTariffRater::rateBrokerageForTerm(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTariffRater::rateLevyForPeril(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.LEVYFORPERIL", 0.85);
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

double NordicCargoTariffRater::rateBrokerageForPeril(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.BROKERAGEFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTariffRater::rateExcessByClass(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.EXCESSBYCLASS", 1.00);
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

double NordicCargoTariffRater::rateSurchargeByAge(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.SURCHARGEBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTariffRater::rateBrokerageByRoute(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.BROKERAGEBYROUTE", 1.25);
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

double NordicCargoTariffRater::rateReserveForTerm(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.RESERVEFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTariffRater::rateBrokerage(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.BROKERAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTariffRater::rateLevyByRoute(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.LEVYBYROUTE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTariffRater::rateLoadingForTerm(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTariffRater::rateSurchargeForTerm(const NordicCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TARIFF.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
