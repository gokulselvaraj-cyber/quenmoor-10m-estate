// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandCessionRater::ApacInlandCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland cession");
    }
}

double ApacInlandCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandCessionRater::baseRate(const ApacInlandCessionInput& in) const {
    const double rate = lookup("APAC_INLAND_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacInlandCessionRater::validate(const ApacInlandCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacInlandCessionRater::rateCommissionByRoute(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.COMMISSIONBYROUTE", 0.85);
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

double ApacInlandCessionRater::rateLoadingByAge(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCessionRater::rateExcessByRoute(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.EXCESSBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCessionRater::rateSurchargeForPeril(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.SURCHARGEFORPERIL", 1.25);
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

double ApacInlandCessionRater::rateReserve(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.RESERVE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCessionRater::rateDiscountForTerm(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.DISCOUNTFORTERM", 1.25);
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

double ApacInlandCessionRater::rateLoadingByRoute(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.LOADINGBYROUTE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCessionRater::rateExcessByClass(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.EXCESSBYCLASS", 1.00);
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

double ApacInlandCessionRater::rateCommission(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.COMMISSION", 0.85);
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

double ApacInlandCessionRater::rateSurchargeByRoute(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.SURCHARGEBYROUTE", 1.00);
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

double ApacInlandCessionRater::rateCommissionByClass(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.COMMISSIONBYCLASS", 0.95);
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

double ApacInlandCessionRater::rateBrokerageByAge(const ApacInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CESSION.BROKERAGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
