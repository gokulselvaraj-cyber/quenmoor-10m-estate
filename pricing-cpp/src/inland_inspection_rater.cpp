// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandInspectionRater::InlandInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland inspection");
    }
}

double InlandInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandInspectionRater::baseRate(const InlandInspectionInput& in) const {
    const double rate = lookup("INLAND_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> InlandInspectionRater::validate(const InlandInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double InlandInspectionRater::rateDiscountForPeril(const InlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSPECTION.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInspectionRater::rateDiscount(const InlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSPECTION.DISCOUNT", 1.00);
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

double InlandInspectionRater::rateSurchargeByAge(const InlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSPECTION.SURCHARGEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandInspectionRater::rateCommissionForPeril(const InlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSPECTION.COMMISSIONFORPERIL", 0.95);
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

double InlandInspectionRater::rateLevyForTerm(const InlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSPECTION.LEVYFORTERM", 1.25);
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

double InlandInspectionRater::rateLoadingByAge(const InlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSPECTION.LOADINGBYAGE", 0.95);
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

double InlandInspectionRater::rateBrokerageByRoute(const InlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSPECTION.BROKERAGEBYROUTE", 1.10);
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

double InlandInspectionRater::rateReserveByAge(const InlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSPECTION.RESERVEBYAGE", 0.95);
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

double InlandInspectionRater::rateSurcharge(const InlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_INSPECTION.SURCHARGE", 1.10);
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

}  // namespace qnm::pricing
