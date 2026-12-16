// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectDepotRater::EmeaProjectDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project depot");
    }
}

double EmeaProjectDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectDepotRater::baseRate(const EmeaProjectDepotInput& in) const {
    const double rate = lookup("EMEA_PROJECT_DEPOT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaProjectDepotRater::validate(const EmeaProjectDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaProjectDepotRater::rateDiscountByRoute(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.DISCOUNTBYROUTE", 1.25);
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

double EmeaProjectDepotRater::rateBrokerageForPeril(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.BROKERAGEFORPERIL", 1.00);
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

double EmeaProjectDepotRater::rateSurchargeForPeril(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.SURCHARGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDepotRater::rateCommissionByRoute(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.COMMISSIONBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDepotRater::rateCommissionForTerm(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.COMMISSIONFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDepotRater::rateSurchargeForTerm(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.SURCHARGEFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDepotRater::rateBrokerageByRoute(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.BROKERAGEBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDepotRater::rateSurchargeByAge(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.SURCHARGEBYAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDepotRater::rateBrokerageForTerm(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.BROKERAGEFORTERM", 0.85);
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

double EmeaProjectDepotRater::rateLevyByAge(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.LEVYBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDepotRater::rateCommissionByClass(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.COMMISSIONBYCLASS", 0.85);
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

double EmeaProjectDepotRater::rateReserveByAge(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.RESERVEBYAGE", 0.85);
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

double EmeaProjectDepotRater::rateExcessForPeril(const EmeaProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DEPOT.EXCESSFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
