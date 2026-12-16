// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetBordereauRater::NordicFleetBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet bordereau");
    }
}

double NordicFleetBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetBordereauRater::baseRate(const NordicFleetBordereauInput& in) const {
    const double rate = lookup("NORDIC_FLEET_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicFleetBordereauRater::validate(const NordicFleetBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicFleetBordereauRater::rateExcessForTerm(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.EXCESSFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBordereauRater::rateSurchargeByRoute(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.SURCHARGEBYROUTE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBordereauRater::rateCommissionByClass(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBordereauRater::rateLevyByClass(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.LEVYBYCLASS", 1.10);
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

double NordicFleetBordereauRater::rateSurcharge(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.SURCHARGE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBordereauRater::rateLoadingForTerm(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.LOADINGFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBordereauRater::rateBrokerageForTerm(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.BROKERAGEFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBordereauRater::rateDiscountByClass(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.DISCOUNTBYCLASS", 1.00);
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

double NordicFleetBordereauRater::rateCommissionForPeril(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.COMMISSIONFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBordereauRater::rateDiscount(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.DISCOUNT", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBordereauRater::rateDiscountForTerm(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.DISCOUNTFORTERM", 0.85);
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

double NordicFleetBordereauRater::rateLevyByRoute(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.LEVYBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetBordereauRater::rateExcessByAge(const NordicFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_BORDEREAU.EXCESSBYAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
