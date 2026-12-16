// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandContainerRater::NordicInlandContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland container");
    }
}

double NordicInlandContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandContainerRater::baseRate(const NordicInlandContainerInput& in) const {
    const double rate = lookup("NORDIC_INLAND_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicInlandContainerRater::validate(const NordicInlandContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double NordicInlandContainerRater::rateExcessByAge(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateLoadingByClass(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.LOADINGBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateExcessForPeril(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.EXCESSFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateLevyForTerm(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.LEVYFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateBrokerage(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.BROKERAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateLevyByClass(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateLoading(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.LOADING", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateCommissionForPeril(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.COMMISSIONFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateSurchargeForPeril(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.SURCHARGEFORPERIL", 1.25);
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

double NordicInlandContainerRater::rateCommissionForTerm(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.COMMISSIONFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateExcess(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.EXCESS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandContainerRater::rateReserveByAge(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.RESERVEBYAGE", 1.25);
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

double NordicInlandContainerRater::rateReserveForTerm(const NordicInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CONTAINER.RESERVEFORTERM", 0.95);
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

}  // namespace qnm::pricing
