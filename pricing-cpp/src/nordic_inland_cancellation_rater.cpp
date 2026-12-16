// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandCancellationRater::NordicInlandCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland cancellation");
    }
}

double NordicInlandCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandCancellationRater::baseRate(const NordicInlandCancellationInput& in) const {
    const double rate = lookup("NORDIC_INLAND_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicInlandCancellationRater::validate(const NordicInlandCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicInlandCancellationRater::rateReserveByAge(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.RESERVEBYAGE", 0.85);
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

double NordicInlandCancellationRater::rateCommissionForTerm(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.COMMISSIONFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateExcessByRoute(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.EXCESSBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateDiscount(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.DISCOUNT", 0.85);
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

double NordicInlandCancellationRater::rateBrokerageForPeril(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.BROKERAGEFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateBrokerageByRoute(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.BROKERAGEBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateDiscountForPeril(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.DISCOUNTFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateCommissionByAge(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.COMMISSIONBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateBrokerageByAge(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.BROKERAGEBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateBrokerageByClass(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.BROKERAGEBYCLASS", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateSurchargeByAge(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.SURCHARGEBYAGE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateLevy(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.LEVY", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandCancellationRater::rateCommissionForPeril(const NordicInlandCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_CANCELLATION.COMMISSIONFORPERIL", 1.25);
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

}  // namespace qnm::pricing
