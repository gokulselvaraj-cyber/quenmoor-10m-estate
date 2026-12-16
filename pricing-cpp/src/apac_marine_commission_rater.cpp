// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineCommissionRater::ApacMarineCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine commission");
    }
}

double ApacMarineCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineCommissionRater::baseRate(const ApacMarineCommissionInput& in) const {
    const double rate = lookup("APAC_MARINE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacMarineCommissionRater::validate(const ApacMarineCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacMarineCommissionRater::rateExcessForPeril(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.EXCESSFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCommissionRater::rateBrokerageForPeril(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.BROKERAGEFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCommissionRater::rateBrokerageByAge(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.BROKERAGEBYAGE", 0.85);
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

double ApacMarineCommissionRater::rateReserveForPeril(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCommissionRater::rateLoadingForPeril(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.LOADINGFORPERIL", 1.00);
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

double ApacMarineCommissionRater::rateCommissionByRoute(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.COMMISSIONBYROUTE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCommissionRater::rateLevy(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.LEVY", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCommissionRater::rateDiscountByAge(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.DISCOUNTBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCommissionRater::rateLoadingByClass(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.LOADINGBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCommissionRater::rateCommissionByAge(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.COMMISSIONBYAGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineCommissionRater::rateSurchargeForTerm(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.SURCHARGEFORTERM", 1.10);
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

double ApacMarineCommissionRater::rateLoadingForTerm(const ApacMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_COMMISSION.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
