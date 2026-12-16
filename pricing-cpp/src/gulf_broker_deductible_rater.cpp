// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerDeductibleRater::GulfBrokerDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker deductible");
    }
}

double GulfBrokerDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerDeductibleRater::baseRate(const GulfBrokerDeductibleInput& in) const {
    const double rate = lookup("GULF_BROKER_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> GulfBrokerDeductibleRater::validate(const GulfBrokerDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfBrokerDeductibleRater::rateCommissionByAge(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.COMMISSIONBYAGE", 1.10);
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

double GulfBrokerDeductibleRater::rateDiscountForTerm(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.DISCOUNTFORTERM", 0.95);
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

double GulfBrokerDeductibleRater::rateDiscount(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.DISCOUNT", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerDeductibleRater::rateCommissionByRoute(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.COMMISSIONBYROUTE", 0.95);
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

double GulfBrokerDeductibleRater::rateCommissionForPeril(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerDeductibleRater::rateExcessForPeril(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.EXCESSFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerDeductibleRater::rateLevy(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.LEVY", 1.10);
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

double GulfBrokerDeductibleRater::rateLevyForTerm(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.LEVYFORTERM", 0.95);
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

double GulfBrokerDeductibleRater::rateBrokerageForPeril(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.BROKERAGEFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerDeductibleRater::rateBrokerageByRoute(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.BROKERAGEBYROUTE", 1.00);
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

double GulfBrokerDeductibleRater::rateLevyByRoute(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.LEVYBYROUTE", 0.95);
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

double GulfBrokerDeductibleRater::rateLoadingForPeril(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.LOADINGFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerDeductibleRater::rateSurcharge(const GulfBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_DEDUCTIBLE.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
