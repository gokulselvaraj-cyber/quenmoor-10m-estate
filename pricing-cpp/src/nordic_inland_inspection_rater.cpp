// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandInspectionRater::NordicInlandInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland inspection");
    }
}

double NordicInlandInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandInspectionRater::baseRate(const NordicInlandInspectionInput& in) const {
    const double rate = lookup("NORDIC_INLAND_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicInlandInspectionRater::validate(const NordicInlandInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double NordicInlandInspectionRater::rateReserve(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.RESERVE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInspectionRater::rateLevy(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.LEVY", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInspectionRater::rateCommission(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.COMMISSION", 0.85);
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

double NordicInlandInspectionRater::rateReserveForPeril(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.RESERVEFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInspectionRater::rateExcessForPeril(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.EXCESSFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInspectionRater::rateDiscountForPeril(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.DISCOUNTFORPERIL", 1.25);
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

double NordicInlandInspectionRater::rateDiscountForTerm(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.DISCOUNTFORTERM", 1.25);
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

double NordicInlandInspectionRater::rateLevyForPeril(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.LEVYFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInspectionRater::rateBrokerageForTerm(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.BROKERAGEFORTERM", 1.25);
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

double NordicInlandInspectionRater::rateCommissionForPeril(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.COMMISSIONFORPERIL", 0.95);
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

double NordicInlandInspectionRater::rateLevyByRoute(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.LEVYBYROUTE", 0.95);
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

double NordicInlandInspectionRater::rateLoadingByRoute(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.LOADINGBYROUTE", 1.00);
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

double NordicInlandInspectionRater::rateLoadingForTerm(const NordicInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSPECTION.LOADINGFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
