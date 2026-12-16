// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageDeductibleRater::EmeaStorageDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage deductible");
    }
}

double EmeaStorageDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageDeductibleRater::baseRate(const EmeaStorageDeductibleInput& in) const {
    const double rate = lookup("EMEA_STORAGE_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaStorageDeductibleRater::validate(const EmeaStorageDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaStorageDeductibleRater::rateLevy(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.LEVY", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDeductibleRater::rateLevyByAge(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.LEVYBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDeductibleRater::rateBrokerageByClass(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.BROKERAGEBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDeductibleRater::rateReserveByRoute(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.RESERVEBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDeductibleRater::rateCommissionForPeril(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.COMMISSIONFORPERIL", 1.00);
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

double EmeaStorageDeductibleRater::rateReserve(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.RESERVE", 1.25);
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

double EmeaStorageDeductibleRater::rateCommission(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.COMMISSION", 1.00);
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

double EmeaStorageDeductibleRater::rateSurchargeForTerm(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.SURCHARGEFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDeductibleRater::rateReserveByAge(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.RESERVEBYAGE", 0.85);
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

double EmeaStorageDeductibleRater::rateDiscountByClass(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.DISCOUNTBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageDeductibleRater::rateLevyByClass(const EmeaStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_DEDUCTIBLE.LEVYBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
