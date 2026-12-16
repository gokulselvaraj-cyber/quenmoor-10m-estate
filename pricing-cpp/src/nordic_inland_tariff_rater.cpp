// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandTariffRater::NordicInlandTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland tariff");
    }
}

double NordicInlandTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandTariffRater::baseRate(const NordicInlandTariffInput& in) const {
    const double rate = lookup("NORDIC_INLAND_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicInlandTariffRater::validate(const NordicInlandTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicInlandTariffRater::rateSurchargeForTerm(const NordicInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TARIFF.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTariffRater::rateCommissionByRoute(const NordicInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TARIFF.COMMISSIONBYROUTE", 1.00);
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

double NordicInlandTariffRater::rateLoading(const NordicInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TARIFF.LOADING", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTariffRater::rateExcessForTerm(const NordicInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TARIFF.EXCESSFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTariffRater::rateLevyForTerm(const NordicInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TARIFF.LEVYFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTariffRater::rateLevyForPeril(const NordicInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TARIFF.LEVYFORPERIL", 0.95);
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

}  // namespace qnm::pricing
