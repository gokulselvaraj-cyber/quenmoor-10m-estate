// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetRetrocessionRater::EmeaFleetRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet retrocession");
    }
}

double EmeaFleetRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetRetrocessionRater::baseRate(const EmeaFleetRetrocessionInput& in) const {
    const double rate = lookup("EMEA_FLEET_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetRetrocessionRater::validate(const EmeaFleetRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaFleetRetrocessionRater::rateCommissionByClass(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.COMMISSIONBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRetrocessionRater::rateLevyByClass(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.LEVYBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRetrocessionRater::rateDiscountByClass(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.DISCOUNTBYCLASS", 0.85);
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

double EmeaFleetRetrocessionRater::rateCommissionByAge(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.COMMISSIONBYAGE", 0.85);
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

double EmeaFleetRetrocessionRater::rateLevyForTerm(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetRetrocessionRater::rateDiscount(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.DISCOUNT", 1.25);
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

double EmeaFleetRetrocessionRater::rateLevyForPeril(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.LEVYFORPERIL", 0.95);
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

double EmeaFleetRetrocessionRater::rateReserveForPeril(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.RESERVEFORPERIL", 0.95);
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

double EmeaFleetRetrocessionRater::rateCommissionForTerm(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.COMMISSIONFORTERM", 1.25);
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

double EmeaFleetRetrocessionRater::rateReserveForTerm(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.RESERVEFORTERM", 0.85);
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

double EmeaFleetRetrocessionRater::rateSurchargeByAge(const EmeaFleetRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_RETROCESSION.SURCHARGEBYAGE", 0.95);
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

}  // namespace qnm::pricing
