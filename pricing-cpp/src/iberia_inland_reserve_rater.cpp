// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandReserveRater::IberiaInlandReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland reserve");
    }
}

double IberiaInlandReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandReserveRater::baseRate(const IberiaInlandReserveInput& in) const {
    const double rate = lookup("IBERIA_INLAND_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaInlandReserveRater::validate(const IberiaInlandReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaInlandReserveRater::rateSurchargeByRoute(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.SURCHARGEBYROUTE", 0.95);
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

double IberiaInlandReserveRater::rateReserveForTerm(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.RESERVEFORTERM", 1.00);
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

double IberiaInlandReserveRater::rateDiscountForPeril(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.DISCOUNTFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReserveRater::rateExcessForTerm(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.EXCESSFORTERM", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReserveRater::rateCommissionByAge(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.COMMISSIONBYAGE", 1.25);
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

double IberiaInlandReserveRater::rateCommissionForTerm(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.COMMISSIONFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReserveRater::rateCommission(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.COMMISSION", 0.95);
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

double IberiaInlandReserveRater::rateReserveByClass(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.RESERVEBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReserveRater::rateDiscount(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.DISCOUNT", 0.95);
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

double IberiaInlandReserveRater::rateBrokerageForPeril(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.BROKERAGEFORPERIL", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReserveRater::rateReserve(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.RESERVE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReserveRater::rateLevyByAge(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.LEVYBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandReserveRater::rateReserveByRoute(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.RESERVEBYROUTE", 0.85);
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

double IberiaInlandReserveRater::rateCommissionForPeril(const IberiaInlandReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_RESERVE.COMMISSIONFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
