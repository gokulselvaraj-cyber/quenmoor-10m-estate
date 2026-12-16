// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoEndorsementRater::NordicCargoEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo endorsement");
    }
}

double NordicCargoEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoEndorsementRater::baseRate(const NordicCargoEndorsementInput& in) const {
    const double rate = lookup("NORDIC_CARGO_ENDORSEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicCargoEndorsementRater::validate(const NordicCargoEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicCargoEndorsementRater::rateReserveForPeril(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.RESERVEFORPERIL", 1.10);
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

double NordicCargoEndorsementRater::rateLevyByRoute(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.LEVYBYROUTE", 1.00);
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

double NordicCargoEndorsementRater::rateBrokerageByRoute(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.BROKERAGEBYROUTE", 1.10);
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

double NordicCargoEndorsementRater::rateReserveByClass(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.RESERVEBYCLASS", 0.85);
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

double NordicCargoEndorsementRater::rateLoadingByRoute(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.LOADINGBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoEndorsementRater::rateSurchargeForPeril(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.SURCHARGEFORPERIL", 0.85);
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

double NordicCargoEndorsementRater::rateLevyByAge(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.LEVYBYAGE", 1.00);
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

double NordicCargoEndorsementRater::rateDiscountForTerm(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.DISCOUNTFORTERM", 1.00);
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

double NordicCargoEndorsementRater::rateExcessByAge(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.EXCESSBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoEndorsementRater::rateBrokerage(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.BROKERAGE", 1.00);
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

double NordicCargoEndorsementRater::rateDiscountForPeril(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.DISCOUNTFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoEndorsementRater::rateReserveByRoute(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.RESERVEBYROUTE", 1.10);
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

double NordicCargoEndorsementRater::rateReserveByAge(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.RESERVEBYAGE", 0.95);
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

double NordicCargoEndorsementRater::rateExcessForPeril(const NordicCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_ENDORSEMENT.EXCESSFORPERIL", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
