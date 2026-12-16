// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityInspectionRater::NordicLiabilityInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability inspection");
    }
}

double NordicLiabilityInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityInspectionRater::baseRate(const NordicLiabilityInspectionInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_INSPECTION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicLiabilityInspectionRater::validate(const NordicLiabilityInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicLiabilityInspectionRater::rateDiscountByClass(const NordicLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSPECTION.DISCOUNTBYCLASS", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInspectionRater::rateLoadingByClass(const NordicLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSPECTION.LOADINGBYCLASS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInspectionRater::rateReserve(const NordicLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSPECTION.RESERVE", 0.95);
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

double NordicLiabilityInspectionRater::rateExcessForPeril(const NordicLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSPECTION.EXCESSFORPERIL", 1.25);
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

double NordicLiabilityInspectionRater::rateBrokerageByRoute(const NordicLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSPECTION.BROKERAGEBYROUTE", 1.25);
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

double NordicLiabilityInspectionRater::rateLoadingForTerm(const NordicLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSPECTION.LOADINGFORTERM", 1.00);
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

double NordicLiabilityInspectionRater::rateSurchargeByAge(const NordicLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSPECTION.SURCHARGEBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityInspectionRater::rateReserveForTerm(const NordicLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSPECTION.RESERVEFORTERM", 1.25);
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

double NordicLiabilityInspectionRater::rateCommissionByClass(const NordicLiabilityInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_INSPECTION.COMMISSIONBYCLASS", 1.25);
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

}  // namespace qnm::pricing
