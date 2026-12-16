// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandPerilRater::IberiaInlandPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland peril");
    }
}

double IberiaInlandPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandPerilRater::baseRate(const IberiaInlandPerilInput& in) const {
    const double rate = lookup("IBERIA_INLAND_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaInlandPerilRater::validate(const IberiaInlandPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaInlandPerilRater::rateReserveByRoute(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.RESERVEBYROUTE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPerilRater::rateSurchargeForPeril(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.SURCHARGEFORPERIL", 0.95);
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

double IberiaInlandPerilRater::rateCommissionByAge(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.COMMISSIONBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPerilRater::rateReserveForPeril(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.RESERVEFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPerilRater::rateLevyForPeril(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.LEVYFORPERIL", 1.00);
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

double IberiaInlandPerilRater::rateExcessByAge(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.EXCESSBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPerilRater::rateBrokerageForPeril(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.BROKERAGEFORPERIL", 0.85);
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

double IberiaInlandPerilRater::rateExcessByRoute(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.EXCESSBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPerilRater::rateDiscountForTerm(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.DISCOUNTFORTERM", 0.95);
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

double IberiaInlandPerilRater::rateCommissionByClass(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.COMMISSIONBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPerilRater::rateReserve(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.RESERVE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPerilRater::rateExcess(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.EXCESS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandPerilRater::rateReserveByAge(const IberiaInlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_PERIL.RESERVEBYAGE", 0.85);
    if (in.tax_amount > 1000) {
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
