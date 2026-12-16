// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityTreatyRater::IberiaLiabilityTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability treaty");
    }
}

double IberiaLiabilityTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityTreatyRater::baseRate(const IberiaLiabilityTreatyInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaLiabilityTreatyRater::validate(const IberiaLiabilityTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaLiabilityTreatyRater::rateExcessForPeril(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.EXCESSFORPERIL", 1.10);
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

double IberiaLiabilityTreatyRater::rateSurchargeForTerm(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.SURCHARGEFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTreatyRater::rateSurcharge(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.SURCHARGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTreatyRater::rateReserve(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.RESERVE", 0.95);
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

double IberiaLiabilityTreatyRater::rateSurchargeByAge(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.SURCHARGEBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTreatyRater::rateDiscountByRoute(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.DISCOUNTBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTreatyRater::rateLevyForPeril(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.LEVYFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityTreatyRater::rateLoading(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.LOADING", 1.25);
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

double IberiaLiabilityTreatyRater::rateSurchargeByClass(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.SURCHARGEBYCLASS", 1.00);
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

double IberiaLiabilityTreatyRater::rateBrokerageByClass(const IberiaLiabilityTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_TREATY.BROKERAGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
