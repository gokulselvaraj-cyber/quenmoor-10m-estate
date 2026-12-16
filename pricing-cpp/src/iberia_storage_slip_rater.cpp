// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageSlipRater::IberiaStorageSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage slip");
    }
}

double IberiaStorageSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageSlipRater::baseRate(const IberiaStorageSlipInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaStorageSlipRater::validate(const IberiaStorageSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaStorageSlipRater::rateBrokerageByClass(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.BROKERAGEBYCLASS", 1.10);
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

double IberiaStorageSlipRater::rateSurchargeForPeril(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.SURCHARGEFORPERIL", 1.25);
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

double IberiaStorageSlipRater::rateReserveForPeril(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.RESERVEFORPERIL", 0.85);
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

double IberiaStorageSlipRater::rateExcessByClass(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.EXCESSBYCLASS", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSlipRater::rateSurchargeForTerm(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.SURCHARGEFORTERM", 0.85);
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

double IberiaStorageSlipRater::rateCommissionForPeril(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.COMMISSIONFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSlipRater::rateLevyForPeril(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.LEVYFORPERIL", 1.00);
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

double IberiaStorageSlipRater::rateSurcharge(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.SURCHARGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageSlipRater::rateLevyByClass(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.LEVYBYCLASS", 0.85);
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

double IberiaStorageSlipRater::rateDiscountForPeril(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.DISCOUNTFORPERIL", 0.95);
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

double IberiaStorageSlipRater::rateDiscountByRoute(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.DISCOUNTBYROUTE", 0.95);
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

double IberiaStorageSlipRater::rateCommissionForTerm(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.COMMISSIONFORTERM", 1.10);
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

double IberiaStorageSlipRater::rateSurchargeByClass(const IberiaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_SLIP.SURCHARGEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
