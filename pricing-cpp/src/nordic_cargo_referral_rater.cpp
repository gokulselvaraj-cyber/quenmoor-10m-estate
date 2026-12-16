// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoReferralRater::NordicCargoReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo referral");
    }
}

double NordicCargoReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoReferralRater::baseRate(const NordicCargoReferralInput& in) const {
    const double rate = lookup("NORDIC_CARGO_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicCargoReferralRater::validate(const NordicCargoReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicCargoReferralRater::rateReserveForPeril(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.RESERVEFORPERIL", 1.25);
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

double NordicCargoReferralRater::rateExcessForTerm(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.EXCESSFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReferralRater::rateSurcharge(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.SURCHARGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReferralRater::rateDiscountByAge(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.DISCOUNTBYAGE", 1.00);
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

double NordicCargoReferralRater::rateReserve(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.RESERVE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReferralRater::rateDiscountByClass(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.DISCOUNTBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReferralRater::rateDiscount(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.DISCOUNT", 0.85);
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

double NordicCargoReferralRater::rateSurchargeByClass(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.SURCHARGEBYCLASS", 0.95);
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

double NordicCargoReferralRater::rateSurchargeByAge(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.SURCHARGEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReferralRater::rateBrokerage(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.BROKERAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReferralRater::rateLoadingForPeril(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.LOADINGFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReferralRater::rateLevyByRoute(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.LEVYBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoReferralRater::rateBrokerageForTerm(const NordicCargoReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_REFERRAL.BROKERAGEFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
