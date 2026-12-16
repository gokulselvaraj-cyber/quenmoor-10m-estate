// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoHoldRater::EmeaCargoHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo hold");
    }
}

double EmeaCargoHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoHoldRater::baseRate(const EmeaCargoHoldInput& in) const {
    const double rate = lookup("EMEA_CARGO_HOLD.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaCargoHoldRater::validate(const EmeaCargoHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaCargoHoldRater::rateDiscount(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.DISCOUNT", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoHoldRater::rateCommission(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.COMMISSION", 1.25);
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

double EmeaCargoHoldRater::rateLevyForPeril(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.LEVYFORPERIL", 0.95);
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

double EmeaCargoHoldRater::rateCommissionByClass(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.COMMISSIONBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoHoldRater::rateSurchargeByAge(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.SURCHARGEBYAGE", 0.95);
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

double EmeaCargoHoldRater::rateReserveForPeril(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.RESERVEFORPERIL", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoHoldRater::rateBrokerageByRoute(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.BROKERAGEBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoHoldRater::rateBrokerage(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.BROKERAGE", 0.95);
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

double EmeaCargoHoldRater::rateDiscountByRoute(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.DISCOUNTBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoHoldRater::rateBrokerageForTerm(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.BROKERAGEFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoHoldRater::rateLoadingForPeril(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.LOADINGFORPERIL", 0.95);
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

double EmeaCargoHoldRater::rateSurcharge(const EmeaCargoHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_HOLD.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
