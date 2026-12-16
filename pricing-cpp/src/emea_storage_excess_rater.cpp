// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageExcessRater::EmeaStorageExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage excess");
    }
}

double EmeaStorageExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageExcessRater::baseRate(const EmeaStorageExcessInput& in) const {
    const double rate = lookup("EMEA_STORAGE_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaStorageExcessRater::validate(const EmeaStorageExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaStorageExcessRater::rateLoadingByRoute(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.LOADINGBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExcessRater::rateDiscountForTerm(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.DISCOUNTFORTERM", 1.00);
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

double EmeaStorageExcessRater::rateBrokerageByRoute(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.BROKERAGEBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExcessRater::rateLevyByAge(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.LEVYBYAGE", 0.95);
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

double EmeaStorageExcessRater::rateCommissionByRoute(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.COMMISSIONBYROUTE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExcessRater::rateBrokerageForPeril(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.BROKERAGEFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExcessRater::rateLevyForPeril(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.LEVYFORPERIL", 1.10);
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

double EmeaStorageExcessRater::rateLoadingByClass(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.LOADINGBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExcessRater::rateReserveByRoute(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.RESERVEBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExcessRater::rateLoadingForPeril(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.LOADINGFORPERIL", 1.25);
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

double EmeaStorageExcessRater::rateSurchargeByAge(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExcessRater::rateReserveForPeril(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.RESERVEFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageExcessRater::rateSurchargeByRoute(const EmeaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_EXCESS.SURCHARGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
