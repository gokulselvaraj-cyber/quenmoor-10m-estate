// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandPortRater::ApacInlandPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland port");
    }
}

double ApacInlandPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandPortRater::baseRate(const ApacInlandPortInput& in) const {
    const double rate = lookup("APAC_INLAND_PORT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacInlandPortRater::validate(const ApacInlandPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacInlandPortRater::rateLevyForTerm(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.LEVYFORTERM", 0.85);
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

double ApacInlandPortRater::rateBrokerage(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.BROKERAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPortRater::rateLevyForPeril(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.LEVYFORPERIL", 1.25);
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

double ApacInlandPortRater::rateLoadingForTerm(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.LOADINGFORTERM", 1.10);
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

double ApacInlandPortRater::rateDiscountForPeril(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPortRater::rateLevyByClass(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.LEVYBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPortRater::rateLoadingForPeril(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.LOADINGFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPortRater::rateExcessByClass(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.EXCESSBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPortRater::rateLoadingByClass(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.LOADINGBYCLASS", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPortRater::rateBrokerageByAge(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.BROKERAGEBYAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPortRater::rateReserveForTerm(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.RESERVEFORTERM", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandPortRater::rateReserveByClass(const ApacInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_PORT.RESERVEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
