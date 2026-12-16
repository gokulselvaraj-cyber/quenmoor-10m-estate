// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineInspectionRater::EmeaMarineInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine inspection");
    }
}

double EmeaMarineInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineInspectionRater::baseRate(const EmeaMarineInspectionInput& in) const {
    const double rate = lookup("EMEA_MARINE_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaMarineInspectionRater::validate(const EmeaMarineInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaMarineInspectionRater::rateLevyForTerm(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.LEVYFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInspectionRater::rateBrokerageByAge(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.BROKERAGEBYAGE", 1.10);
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

double EmeaMarineInspectionRater::rateSurchargeByRoute(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.SURCHARGEBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInspectionRater::rateCommissionForPeril(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.COMMISSIONFORPERIL", 1.00);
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

double EmeaMarineInspectionRater::rateBrokerageByClass(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.BROKERAGEBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInspectionRater::rateReserveByClass(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.RESERVEBYCLASS", 1.25);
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

double EmeaMarineInspectionRater::rateReserveForTerm(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.RESERVEFORTERM", 1.10);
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

double EmeaMarineInspectionRater::rateSurchargeByAge(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.SURCHARGEBYAGE", 1.10);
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

double EmeaMarineInspectionRater::rateLoading(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.LOADING", 1.25);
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

double EmeaMarineInspectionRater::rateDiscountByClass(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.DISCOUNTBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInspectionRater::rateLevyByRoute(const EmeaMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSPECTION.LEVYBYROUTE", 1.00);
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

}  // namespace qnm::pricing
