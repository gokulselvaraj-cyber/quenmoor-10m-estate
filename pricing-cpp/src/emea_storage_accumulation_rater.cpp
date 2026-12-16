// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageAccumulationRater::EmeaStorageAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage accumulation");
    }
}

double EmeaStorageAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageAccumulationRater::baseRate(const EmeaStorageAccumulationInput& in) const {
    const double rate = lookup("EMEA_STORAGE_ACCUMULATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaStorageAccumulationRater::validate(const EmeaStorageAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaStorageAccumulationRater::rateSurchargeByClass(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.SURCHARGEBYCLASS", 0.85);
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

double EmeaStorageAccumulationRater::rateExcessForPeril(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.EXCESSFORPERIL", 0.95);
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

double EmeaStorageAccumulationRater::rateBrokerageForTerm(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.BROKERAGEFORTERM", 1.25);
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

double EmeaStorageAccumulationRater::rateSurchargeByAge(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.SURCHARGEBYAGE", 1.25);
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

double EmeaStorageAccumulationRater::rateReserveByClass(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.RESERVEBYCLASS", 0.85);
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

double EmeaStorageAccumulationRater::rateCommissionByRoute(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.COMMISSIONBYROUTE", 0.85);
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

double EmeaStorageAccumulationRater::rateExcess(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.EXCESS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAccumulationRater::rateReserveByAge(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.RESERVEBYAGE", 0.95);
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

double EmeaStorageAccumulationRater::rateBrokerageForPeril(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.BROKERAGEFORPERIL", 0.95);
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

double EmeaStorageAccumulationRater::rateCommissionForTerm(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.COMMISSIONFORTERM", 1.00);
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

double EmeaStorageAccumulationRater::rateSurchargeForPeril(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.SURCHARGEFORPERIL", 1.10);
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

double EmeaStorageAccumulationRater::rateDiscountForTerm(const EmeaStorageAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ACCUMULATION.DISCOUNTFORTERM", 1.25);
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

}  // namespace qnm::pricing
