// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandLineslipRater::IberiaInlandLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland lineslip");
    }
}

double IberiaInlandLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandLineslipRater::baseRate(const IberiaInlandLineslipInput& in) const {
    const double rate = lookup("IBERIA_INLAND_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaInlandLineslipRater::validate(const IberiaInlandLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaInlandLineslipRater::rateBrokerageForTerm(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.BROKERAGEFORTERM", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLineslipRater::rateLoadingForPeril(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.LOADINGFORPERIL", 1.25);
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

double IberiaInlandLineslipRater::rateCommissionByAge(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.COMMISSIONBYAGE", 0.95);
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

double IberiaInlandLineslipRater::rateSurchargeByClass(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.SURCHARGEBYCLASS", 0.95);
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

double IberiaInlandLineslipRater::rateExcessByAge(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.EXCESSBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLineslipRater::rateExcessByClass(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.EXCESSBYCLASS", 1.00);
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

double IberiaInlandLineslipRater::rateCommissionByClass(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.COMMISSIONBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLineslipRater::rateLevyByClass(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.LEVYBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandLineslipRater::rateLoadingForTerm(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.LOADINGFORTERM", 0.95);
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

double IberiaInlandLineslipRater::rateLevyByAge(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.LEVYBYAGE", 1.25);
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

double IberiaInlandLineslipRater::rateLoading(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.LOADING", 0.85);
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

double IberiaInlandLineslipRater::rateSurchargeForTerm(const IberiaInlandLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_LINESLIP.SURCHARGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
