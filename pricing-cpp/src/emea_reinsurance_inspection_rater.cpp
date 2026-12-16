// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceInspectionRater::EmeaReinsuranceInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance inspection");
    }
}

double EmeaReinsuranceInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceInspectionRater::baseRate(const EmeaReinsuranceInspectionInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceInspectionRater::validate(const EmeaReinsuranceInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaReinsuranceInspectionRater::rateDiscountForPeril(const EmeaReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSPECTION.DISCOUNTFORPERIL", 1.00);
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

double EmeaReinsuranceInspectionRater::rateCommissionByClass(const EmeaReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSPECTION.COMMISSIONBYCLASS", 1.25);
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

double EmeaReinsuranceInspectionRater::rateLevyByRoute(const EmeaReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSPECTION.LEVYBYROUTE", 1.10);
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

double EmeaReinsuranceInspectionRater::rateReserveByAge(const EmeaReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSPECTION.RESERVEBYAGE", 1.10);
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

double EmeaReinsuranceInspectionRater::rateExcessForTerm(const EmeaReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSPECTION.EXCESSFORTERM", 1.00);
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

double EmeaReinsuranceInspectionRater::rateExcess(const EmeaReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSPECTION.EXCESS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInspectionRater::rateReserveForPeril(const EmeaReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSPECTION.RESERVEFORPERIL", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInspectionRater::rateBrokerageForPeril(const EmeaReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSPECTION.BROKERAGEFORPERIL", 0.85);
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
