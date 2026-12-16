// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreInspectionRater::AmerOffshoreInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore inspection");
    }
}

double AmerOffshoreInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreInspectionRater::baseRate(const AmerOffshoreInspectionInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerOffshoreInspectionRater::validate(const AmerOffshoreInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerOffshoreInspectionRater::rateLoadingByClass(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.LOADINGBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInspectionRater::rateLevyForPeril(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.LEVYFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInspectionRater::rateLevyByRoute(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.LEVYBYROUTE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInspectionRater::rateLoadingByRoute(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.LOADINGBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreInspectionRater::rateCommissionByAge(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.COMMISSIONBYAGE", 1.10);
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

double AmerOffshoreInspectionRater::rateSurchargeForTerm(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.SURCHARGEFORTERM", 1.10);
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

double AmerOffshoreInspectionRater::rateExcessForPeril(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.EXCESSFORPERIL", 1.10);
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

double AmerOffshoreInspectionRater::rateBrokerageForPeril(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.BROKERAGEFORPERIL", 0.95);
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

double AmerOffshoreInspectionRater::rateBrokerageByClass(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.BROKERAGEBYCLASS", 1.00);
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

double AmerOffshoreInspectionRater::rateDiscountForPeril(const AmerOffshoreInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_INSPECTION.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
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
