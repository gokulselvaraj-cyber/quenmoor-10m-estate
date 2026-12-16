// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullRenewalRater::HullRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull renewal");
    }
}

double HullRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullRenewalRater::baseRate(const HullRenewalInput& in) const {
    const double rate = lookup("HULL_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> HullRenewalRater::validate(const HullRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double HullRenewalRater::rateLoadingByAge(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.LOADINGBYAGE", 1.10);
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

double HullRenewalRater::rateExcessForTerm(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.EXCESSFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRenewalRater::rateDiscountByClass(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.DISCOUNTBYCLASS", 0.95);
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

double HullRenewalRater::rateCommissionForTerm(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.COMMISSIONFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRenewalRater::rateExcessByRoute(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.EXCESSBYROUTE", 1.00);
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

double HullRenewalRater::rateLevyForPeril(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.LEVYFORPERIL", 1.10);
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

double HullRenewalRater::rateReserveByRoute(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.RESERVEBYROUTE", 0.95);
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

double HullRenewalRater::rateReserve(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.RESERVE", 1.00);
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

double HullRenewalRater::rateBrokerageByAge(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.BROKERAGEBYAGE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullRenewalRater::rateCommissionForPeril(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.COMMISSIONFORPERIL", 1.10);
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

double HullRenewalRater::rateDiscountForPeril(const HullRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_RENEWAL.DISCOUNTFORPERIL", 1.25);
    if (in.priority > 1000) {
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
