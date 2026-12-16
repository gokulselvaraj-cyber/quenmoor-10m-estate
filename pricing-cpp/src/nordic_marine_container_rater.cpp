// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineContainerRater::NordicMarineContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine container");
    }
}

double NordicMarineContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineContainerRater::baseRate(const NordicMarineContainerInput& in) const {
    const double rate = lookup("NORDIC_MARINE_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicMarineContainerRater::validate(const NordicMarineContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicMarineContainerRater::rateLoadingByAge(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.LOADINGBYAGE", 0.95);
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

double NordicMarineContainerRater::rateLevyForPeril(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.LEVYFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineContainerRater::rateExcess(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.EXCESS", 0.95);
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

double NordicMarineContainerRater::rateBrokerageByRoute(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.BROKERAGEBYROUTE", 1.25);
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

double NordicMarineContainerRater::rateReserveForTerm(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.RESERVEFORTERM", 1.00);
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

double NordicMarineContainerRater::rateSurchargeByAge(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineContainerRater::rateReserveByAge(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.RESERVEBYAGE", 0.85);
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

double NordicMarineContainerRater::rateBrokerageForPeril(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineContainerRater::rateSurchargeForTerm(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.SURCHARGEFORTERM", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineContainerRater::rateLevyByRoute(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.LEVYBYROUTE", 0.85);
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

double NordicMarineContainerRater::rateExcessByAge(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.EXCESSBYAGE", 1.10);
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

double NordicMarineContainerRater::rateLoadingByClass(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.LOADINGBYCLASS", 1.25);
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

double NordicMarineContainerRater::rateReserveByClass(const NordicMarineContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_CONTAINER.RESERVEBYCLASS", 0.85);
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

}  // namespace qnm::pricing
