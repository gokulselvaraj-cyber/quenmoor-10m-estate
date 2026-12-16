// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStoragePerilRater::IberiaStoragePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage peril");
    }
}

double IberiaStoragePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStoragePerilRater::baseRate(const IberiaStoragePerilInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaStoragePerilRater::validate(const IberiaStoragePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double IberiaStoragePerilRater::rateDiscountByRoute(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.DISCOUNTBYROUTE", 1.25);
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

double IberiaStoragePerilRater::rateSurchargeByRoute(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.SURCHARGEBYROUTE", 1.10);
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

double IberiaStoragePerilRater::rateLevyByAge(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.LEVYBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePerilRater::rateReserveByAge(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.RESERVEBYAGE", 1.10);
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

double IberiaStoragePerilRater::rateCommissionByRoute(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.COMMISSIONBYROUTE", 0.85);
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

double IberiaStoragePerilRater::rateReserve(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.RESERVE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePerilRater::rateExcess(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.EXCESS", 0.95);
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

double IberiaStoragePerilRater::rateLoading(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.LOADING", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePerilRater::rateBrokerageByClass(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.BROKERAGEBYCLASS", 0.85);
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

double IberiaStoragePerilRater::rateLevyForTerm(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.LEVYFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePerilRater::rateSurchargeForPeril(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.SURCHARGEFORPERIL", 0.95);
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

double IberiaStoragePerilRater::rateReserveForPeril(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.RESERVEFORPERIL", 0.85);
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

double IberiaStoragePerilRater::rateDiscount(const IberiaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PERIL.DISCOUNT", 1.00);
    if (in.deductible_amount > 1000) {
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
