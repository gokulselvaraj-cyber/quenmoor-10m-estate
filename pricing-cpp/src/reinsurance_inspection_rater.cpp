// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceInspectionRater::ReinsuranceInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance inspection");
    }
}

double ReinsuranceInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceInspectionRater::baseRate(const ReinsuranceInspectionInput& in) const {
    const double rate = lookup("REINSURANCE_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ReinsuranceInspectionRater::validate(const ReinsuranceInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ReinsuranceInspectionRater::rateDiscountByRoute(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.DISCOUNTBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInspectionRater::rateExcessForPeril(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.EXCESSFORPERIL", 0.85);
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

double ReinsuranceInspectionRater::rateBrokerageForPeril(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.BROKERAGEFORPERIL", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInspectionRater::rateExcessByRoute(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.EXCESSBYROUTE", 1.00);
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

double ReinsuranceInspectionRater::rateBrokerage(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.BROKERAGE", 0.85);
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

double ReinsuranceInspectionRater::rateReserveByAge(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.RESERVEBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInspectionRater::rateDiscount(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.DISCOUNT", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInspectionRater::rateExcessForTerm(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.EXCESSFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInspectionRater::rateSurchargeForPeril(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInspectionRater::rateCommissionByAge(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.COMMISSIONBYAGE", 1.25);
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

double ReinsuranceInspectionRater::rateExcessByClass(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.EXCESSBYCLASS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInspectionRater::rateBrokerageByRoute(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.BROKERAGEBYROUTE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInspectionRater::rateBrokerageForTerm(const ReinsuranceInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSPECTION.BROKERAGEFORTERM", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
