// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageAdjusterRater::EmeaStorageAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage adjuster");
    }
}

double EmeaStorageAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageAdjusterRater::baseRate(const EmeaStorageAdjusterInput& in) const {
    const double rate = lookup("EMEA_STORAGE_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaStorageAdjusterRater::validate(const EmeaStorageAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaStorageAdjusterRater::rateCommissionByClass(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.COMMISSIONBYCLASS", 0.85);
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

double EmeaStorageAdjusterRater::rateDiscountByAge(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.DISCOUNTBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAdjusterRater::rateLevyByAge(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.LEVYBYAGE", 1.10);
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

double EmeaStorageAdjusterRater::rateReserveByRoute(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.RESERVEBYROUTE", 1.25);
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

double EmeaStorageAdjusterRater::rateReserveForPeril(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.RESERVEFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAdjusterRater::rateDiscountForTerm(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.DISCOUNTFORTERM", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAdjusterRater::rateSurcharge(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.SURCHARGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAdjusterRater::rateCommissionForPeril(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.COMMISSIONFORPERIL", 0.95);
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

double EmeaStorageAdjusterRater::rateCommissionByAge(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.COMMISSIONBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAdjusterRater::rateExcessForTerm(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.EXCESSFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAdjusterRater::rateBrokerageByAge(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.BROKERAGEBYAGE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageAdjusterRater::rateSurchargeForTerm(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.SURCHARGEFORTERM", 0.95);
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

double EmeaStorageAdjusterRater::rateExcessByClass(const EmeaStorageAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ADJUSTER.EXCESSBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
