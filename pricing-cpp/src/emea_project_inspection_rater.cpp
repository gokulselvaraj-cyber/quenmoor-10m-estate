// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectInspectionRater::EmeaProjectInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project inspection");
    }
}

double EmeaProjectInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectInspectionRater::baseRate(const EmeaProjectInspectionInput& in) const {
    const double rate = lookup("EMEA_PROJECT_INSPECTION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaProjectInspectionRater::validate(const EmeaProjectInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaProjectInspectionRater::rateExcessForPeril(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.EXCESSFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInspectionRater::rateReserveForPeril(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.RESERVEFORPERIL", 1.00);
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

double EmeaProjectInspectionRater::rateReserveByAge(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.RESERVEBYAGE", 0.95);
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

double EmeaProjectInspectionRater::rateDiscountByAge(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.DISCOUNTBYAGE", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInspectionRater::rateLevyForTerm(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.LEVYFORTERM", 1.00);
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

double EmeaProjectInspectionRater::rateLoadingByAge(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.LOADINGBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInspectionRater::rateLoadingByClass(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.LOADINGBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInspectionRater::rateSurchargeForTerm(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInspectionRater::rateReserveForTerm(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.RESERVEFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInspectionRater::rateLevyByClass(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.LEVYBYCLASS", 1.00);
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

double EmeaProjectInspectionRater::rateBrokerage(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.BROKERAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInspectionRater::rateLevyForPeril(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.LEVYFORPERIL", 1.00);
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

double EmeaProjectInspectionRater::rateBrokerageForTerm(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.BROKERAGEFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectInspectionRater::rateLoadingForTerm(const EmeaProjectInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_INSPECTION.LOADINGFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
