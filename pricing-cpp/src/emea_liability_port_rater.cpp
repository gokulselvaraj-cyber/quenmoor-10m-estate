// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityPortRater::EmeaLiabilityPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability port");
    }
}

double EmeaLiabilityPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityPortRater::baseRate(const EmeaLiabilityPortInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityPortRater::validate(const EmeaLiabilityPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaLiabilityPortRater::rateLoadingByAge(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.LOADINGBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPortRater::rateDiscountForPeril(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.DISCOUNTFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPortRater::rateReserveByRoute(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.RESERVEBYROUTE", 0.85);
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

double EmeaLiabilityPortRater::rateSurchargeByAge(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.SURCHARGEBYAGE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPortRater::rateExcessForTerm(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.EXCESSFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPortRater::rateSurchargeForTerm(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.SURCHARGEFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPortRater::rateSurcharge(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.SURCHARGE", 0.85);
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

double EmeaLiabilityPortRater::rateReserve(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.RESERVE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityPortRater::rateLevyByAge(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.LEVYBYAGE", 1.25);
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

double EmeaLiabilityPortRater::rateDiscountByRoute(const EmeaLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_PORT.DISCOUNTBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
