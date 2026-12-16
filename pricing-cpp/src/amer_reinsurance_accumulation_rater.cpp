// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceAccumulationRater::AmerReinsuranceAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance accumulation");
    }
}

double AmerReinsuranceAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceAccumulationRater::baseRate(const AmerReinsuranceAccumulationInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_ACCUMULATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerReinsuranceAccumulationRater::validate(const AmerReinsuranceAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerReinsuranceAccumulationRater::rateDiscountForPeril(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAccumulationRater::rateDiscountByRoute(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.DISCOUNTBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAccumulationRater::rateCommissionForTerm(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.COMMISSIONFORTERM", 1.00);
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

double AmerReinsuranceAccumulationRater::rateLoadingByRoute(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAccumulationRater::rateBrokerageByRoute(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.BROKERAGEBYROUTE", 1.25);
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

double AmerReinsuranceAccumulationRater::rateDiscount(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.DISCOUNT", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAccumulationRater::rateCommissionByClass(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.COMMISSIONBYCLASS", 0.95);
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

double AmerReinsuranceAccumulationRater::rateLoadingByClass(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.LOADINGBYCLASS", 1.10);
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

double AmerReinsuranceAccumulationRater::rateReserveByRoute(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.RESERVEBYROUTE", 1.00);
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

double AmerReinsuranceAccumulationRater::rateSurchargeByAge(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.SURCHARGEBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAccumulationRater::rateLoadingForPeril(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.LOADINGFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAccumulationRater::rateBrokerageByClass(const AmerReinsuranceAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ACCUMULATION.BROKERAGEBYCLASS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
