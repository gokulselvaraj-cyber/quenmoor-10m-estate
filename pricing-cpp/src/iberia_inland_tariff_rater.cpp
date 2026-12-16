// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandTariffRater::IberiaInlandTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland tariff");
    }
}

double IberiaInlandTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandTariffRater::baseRate(const IberiaInlandTariffInput& in) const {
    const double rate = lookup("IBERIA_INLAND_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaInlandTariffRater::validate(const IberiaInlandTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaInlandTariffRater::rateDiscountByClass(const IberiaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TARIFF.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandTariffRater::rateCommissionByClass(const IberiaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TARIFF.COMMISSIONBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandTariffRater::rateReserve(const IberiaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TARIFF.RESERVE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandTariffRater::rateSurchargeForPeril(const IberiaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TARIFF.SURCHARGEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandTariffRater::rateLoadingForPeril(const IberiaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TARIFF.LOADINGFORPERIL", 1.25);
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

double IberiaInlandTariffRater::rateSurchargeByClass(const IberiaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TARIFF.SURCHARGEBYCLASS", 0.85);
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

double IberiaInlandTariffRater::rateExcessForPeril(const IberiaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TARIFF.EXCESSFORPERIL", 1.10);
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

}  // namespace qnm::pricing
