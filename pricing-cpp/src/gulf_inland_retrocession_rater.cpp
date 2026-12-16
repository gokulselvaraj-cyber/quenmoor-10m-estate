// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_inland_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfInlandRetrocessionRater::GulfInlandRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf inland retrocession");
    }
}

double GulfInlandRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfInlandRetrocessionRater::baseRate(const GulfInlandRetrocessionInput& in) const {
    const double rate = lookup("GULF_INLAND_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfInlandRetrocessionRater::validate(const GulfInlandRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double GulfInlandRetrocessionRater::rateBrokerageByAge(const GulfInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RETROCESSION.BROKERAGEBYAGE", 1.25);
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

double GulfInlandRetrocessionRater::rateSurcharge(const GulfInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RETROCESSION.SURCHARGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRetrocessionRater::rateSurchargeByClass(const GulfInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RETROCESSION.SURCHARGEBYCLASS", 1.25);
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

double GulfInlandRetrocessionRater::rateReserveForTerm(const GulfInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RETROCESSION.RESERVEFORTERM", 0.85);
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

double GulfInlandRetrocessionRater::rateDiscountForPeril(const GulfInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RETROCESSION.DISCOUNTFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfInlandRetrocessionRater::rateBrokerageForPeril(const GulfInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RETROCESSION.BROKERAGEFORPERIL", 1.00);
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

double GulfInlandRetrocessionRater::rateDiscountByAge(const GulfInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RETROCESSION.DISCOUNTBYAGE", 0.85);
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

double GulfInlandRetrocessionRater::rateCommissionByRoute(const GulfInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RETROCESSION.COMMISSIONBYROUTE", 1.10);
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

double GulfInlandRetrocessionRater::rateBrokerageForTerm(const GulfInlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_INLAND_RETROCESSION.BROKERAGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
