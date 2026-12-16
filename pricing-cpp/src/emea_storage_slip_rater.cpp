// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageSlipRater::EmeaStorageSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage slip");
    }
}

double EmeaStorageSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageSlipRater::baseRate(const EmeaStorageSlipInput& in) const {
    const double rate = lookup("EMEA_STORAGE_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaStorageSlipRater::validate(const EmeaStorageSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaStorageSlipRater::rateExcessByClass(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.EXCESSBYCLASS", 0.95);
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

double EmeaStorageSlipRater::rateLevyByClass(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.LEVYBYCLASS", 1.25);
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

double EmeaStorageSlipRater::rateDiscountForPeril(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.DISCOUNTFORPERIL", 0.85);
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

double EmeaStorageSlipRater::rateBrokerageByRoute(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSlipRater::rateBrokerageByAge(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.BROKERAGEBYAGE", 1.10);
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

double EmeaStorageSlipRater::rateExcess(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.EXCESS", 1.00);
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

double EmeaStorageSlipRater::rateLevy(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.LEVY", 0.95);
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

double EmeaStorageSlipRater::rateExcessByRoute(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.EXCESSBYROUTE", 1.00);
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

double EmeaStorageSlipRater::rateCommissionForTerm(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.COMMISSIONFORTERM", 1.00);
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

double EmeaStorageSlipRater::rateDiscountByClass(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.DISCOUNTBYCLASS", 1.00);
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

double EmeaStorageSlipRater::rateSurchargeByClass(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSlipRater::rateCommissionByClass(const EmeaStorageSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SLIP.COMMISSIONBYCLASS", 1.25);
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

}  // namespace qnm::pricing
