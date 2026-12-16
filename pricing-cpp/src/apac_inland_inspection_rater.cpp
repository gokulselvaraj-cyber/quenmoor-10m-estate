// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandInspectionRater::ApacInlandInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland inspection");
    }
}

double ApacInlandInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandInspectionRater::baseRate(const ApacInlandInspectionInput& in) const {
    const double rate = lookup("APAC_INLAND_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacInlandInspectionRater::validate(const ApacInlandInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacInlandInspectionRater::rateExcessForPeril(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.EXCESSFORPERIL", 1.00);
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

double ApacInlandInspectionRater::rateSurchargeByRoute(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.SURCHARGEBYROUTE", 1.25);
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

double ApacInlandInspectionRater::rateCommissionByRoute(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.COMMISSIONBYROUTE", 0.95);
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

double ApacInlandInspectionRater::rateSurcharge(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.SURCHARGE", 0.85);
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

double ApacInlandInspectionRater::rateReserveForTerm(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.RESERVEFORTERM", 1.10);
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

double ApacInlandInspectionRater::rateCommission(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.COMMISSION", 1.25);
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

double ApacInlandInspectionRater::rateLevyForPeril(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.LEVYFORPERIL", 1.00);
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

double ApacInlandInspectionRater::rateDiscountByClass(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.DISCOUNTBYCLASS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInspectionRater::rateBrokerageByAge(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.BROKERAGEBYAGE", 1.00);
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

double ApacInlandInspectionRater::rateCommissionForPeril(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.COMMISSIONFORPERIL", 1.00);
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

double ApacInlandInspectionRater::rateLevyForTerm(const ApacInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSPECTION.LEVYFORTERM", 1.10);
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

}  // namespace qnm::pricing
