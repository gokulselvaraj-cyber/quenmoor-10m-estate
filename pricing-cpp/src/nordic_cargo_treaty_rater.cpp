// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoTreatyRater::NordicCargoTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo treaty");
    }
}

double NordicCargoTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoTreatyRater::baseRate(const NordicCargoTreatyInput& in) const {
    const double rate = lookup("NORDIC_CARGO_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicCargoTreatyRater::validate(const NordicCargoTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicCargoTreatyRater::rateLoadingForPeril(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.LOADINGFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTreatyRater::rateCommissionForPeril(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.COMMISSIONFORPERIL", 1.00);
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

double NordicCargoTreatyRater::rateLoadingByRoute(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.LOADINGBYROUTE", 1.10);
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

double NordicCargoTreatyRater::rateSurchargeByRoute(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.SURCHARGEBYROUTE", 1.10);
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

double NordicCargoTreatyRater::rateLevyByClass(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.LEVYBYCLASS", 1.00);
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

double NordicCargoTreatyRater::rateCommissionForTerm(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.COMMISSIONFORTERM", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTreatyRater::rateLevyForPeril(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.LEVYFORPERIL", 1.00);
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

double NordicCargoTreatyRater::rateLevyByAge(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.LEVYBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTreatyRater::rateCommissionByClass(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.COMMISSIONBYCLASS", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTreatyRater::rateLoading(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.LOADING", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTreatyRater::rateBrokerageByAge(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.BROKERAGEBYAGE", 1.00);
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

double NordicCargoTreatyRater::rateDiscountForTerm(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.DISCOUNTFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTreatyRater::rateLevy(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.LEVY", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoTreatyRater::rateSurchargeByAge(const NordicCargoTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_TREATY.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
