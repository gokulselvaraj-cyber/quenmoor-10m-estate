// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineInspectionRater::ApacMarineInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine inspection");
    }
}

double ApacMarineInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineInspectionRater::baseRate(const ApacMarineInspectionInput& in) const {
    const double rate = lookup("APAC_MARINE_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacMarineInspectionRater::validate(const ApacMarineInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacMarineInspectionRater::rateDiscountForPeril(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInspectionRater::rateLevy(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.LEVY", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInspectionRater::rateCommissionByAge(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.COMMISSIONBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInspectionRater::rateBrokerageByAge(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInspectionRater::rateCommissionByClass(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.COMMISSIONBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInspectionRater::rateExcessForTerm(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.EXCESSFORTERM", 0.95);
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

double ApacMarineInspectionRater::rateDiscount(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.DISCOUNT", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInspectionRater::rateExcessForPeril(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInspectionRater::rateLoading(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.LOADING", 1.00);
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

double ApacMarineInspectionRater::rateSurchargeByClass(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.SURCHARGEBYCLASS", 1.25);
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

double ApacMarineInspectionRater::rateSurchargeByAge(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.SURCHARGEBYAGE", 1.00);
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

double ApacMarineInspectionRater::rateLoadingByRoute(const ApacMarineInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSPECTION.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
