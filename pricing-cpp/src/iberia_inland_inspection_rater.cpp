// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandInspectionRater::IberiaInlandInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland inspection");
    }
}

double IberiaInlandInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandInspectionRater::baseRate(const IberiaInlandInspectionInput& in) const {
    const double rate = lookup("IBERIA_INLAND_INSPECTION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaInlandInspectionRater::validate(const IberiaInlandInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaInlandInspectionRater::rateLoadingByClass(const IberiaInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INSPECTION.LOADINGBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInspectionRater::rateCommissionByRoute(const IberiaInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INSPECTION.COMMISSIONBYROUTE", 0.85);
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

double IberiaInlandInspectionRater::rateBrokerageForTerm(const IberiaInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INSPECTION.BROKERAGEFORTERM", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandInspectionRater::rateSurchargeByRoute(const IberiaInlandInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_INSPECTION.SURCHARGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
