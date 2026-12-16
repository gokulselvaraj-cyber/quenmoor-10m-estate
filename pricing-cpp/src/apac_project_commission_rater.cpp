// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectCommissionRater::ApacProjectCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project commission");
    }
}

double ApacProjectCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectCommissionRater::baseRate(const ApacProjectCommissionInput& in) const {
    const double rate = lookup("APAC_PROJECT_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacProjectCommissionRater::validate(const ApacProjectCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacProjectCommissionRater::rateLevyByAge(const ApacProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COMMISSION.LEVYBYAGE", 0.95);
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

double ApacProjectCommissionRater::rateDiscountByClass(const ApacProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COMMISSION.DISCOUNTBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCommissionRater::rateLevyByClass(const ApacProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COMMISSION.LEVYBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCommissionRater::rateReserveByRoute(const ApacProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COMMISSION.RESERVEBYROUTE", 1.00);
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

double ApacProjectCommissionRater::rateSurchargeForTerm(const ApacProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COMMISSION.SURCHARGEFORTERM", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCommissionRater::rateBrokerageByAge(const ApacProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COMMISSION.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCommissionRater::rateCommissionForPeril(const ApacProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COMMISSION.COMMISSIONFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCommissionRater::rateExcessByRoute(const ApacProjectCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_COMMISSION.EXCESSBYROUTE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
