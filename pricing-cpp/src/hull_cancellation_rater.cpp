// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullCancellationRater::HullCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull cancellation");
    }
}

double HullCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullCancellationRater::baseRate(const HullCancellationInput& in) const {
    const double rate = lookup("HULL_CANCELLATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> HullCancellationRater::validate(const HullCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double HullCancellationRater::rateReserveByAge(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.RESERVEBYAGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCancellationRater::rateLoadingForPeril(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.LOADINGFORPERIL", 1.10);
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

double HullCancellationRater::rateBrokerageByRoute(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.BROKERAGEBYROUTE", 1.25);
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

double HullCancellationRater::rateSurcharge(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.SURCHARGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCancellationRater::rateCommissionByAge(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.COMMISSIONBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCancellationRater::rateReserveForTerm(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.RESERVEFORTERM", 0.95);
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

double HullCancellationRater::rateLevyForPeril(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.LEVYFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCancellationRater::rateBrokerageByClass(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.BROKERAGEBYCLASS", 1.00);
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

double HullCancellationRater::rateLevyByRoute(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.LEVYBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCancellationRater::rateCommissionByRoute(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.COMMISSIONBYROUTE", 0.85);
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

double HullCancellationRater::rateExcessByAge(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.EXCESSBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCancellationRater::rateDiscountByAge(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.DISCOUNTBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCancellationRater::rateLoading(const HullCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CANCELLATION.LOADING", 1.10);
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

}  // namespace qnm::pricing
