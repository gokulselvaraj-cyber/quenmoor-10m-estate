// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreInspectionRater::EmeaOffshoreInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore inspection");
    }
}

double EmeaOffshoreInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreInspectionRater::baseRate(const EmeaOffshoreInspectionInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaOffshoreInspectionRater::validate(const EmeaOffshoreInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaOffshoreInspectionRater::rateBrokerageByClass(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.BROKERAGEBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInspectionRater::rateLevyByRoute(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.LEVYBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInspectionRater::rateSurchargeByAge(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.SURCHARGEBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInspectionRater::rateExcessByClass(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.EXCESSBYCLASS", 1.10);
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

double EmeaOffshoreInspectionRater::rateDiscount(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.DISCOUNT", 0.85);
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

double EmeaOffshoreInspectionRater::rateSurcharge(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.SURCHARGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInspectionRater::rateSurchargeByClass(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.SURCHARGEBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInspectionRater::rateDiscountForTerm(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.DISCOUNTFORTERM", 0.85);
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

double EmeaOffshoreInspectionRater::rateLoadingByAge(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInspectionRater::rateLoadingForPeril(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.LOADINGFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreInspectionRater::rateSurchargeByRoute(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.SURCHARGEBYROUTE", 0.95);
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

double EmeaOffshoreInspectionRater::rateLevy(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.LEVY", 1.25);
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

double EmeaOffshoreInspectionRater::rateExcessForPeril(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.EXCESSFORPERIL", 1.00);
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

double EmeaOffshoreInspectionRater::rateExcessByAge(const EmeaOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_INSPECTION.EXCESSBYAGE", 1.00);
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

}  // namespace qnm::pricing
