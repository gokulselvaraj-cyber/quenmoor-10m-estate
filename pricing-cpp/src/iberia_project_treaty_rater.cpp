// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectTreatyRater::IberiaProjectTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project treaty");
    }
}

double IberiaProjectTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectTreatyRater::baseRate(const IberiaProjectTreatyInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaProjectTreatyRater::validate(const IberiaProjectTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaProjectTreatyRater::rateSurcharge(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.SURCHARGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectTreatyRater::rateReserveByClass(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.RESERVEBYCLASS", 1.00);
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

double IberiaProjectTreatyRater::rateExcessByAge(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.EXCESSBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectTreatyRater::rateDiscountByAge(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.DISCOUNTBYAGE", 1.10);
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

double IberiaProjectTreatyRater::rateReserveForTerm(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.RESERVEFORTERM", 1.25);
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

double IberiaProjectTreatyRater::rateReserveByAge(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.RESERVEBYAGE", 1.25);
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

double IberiaProjectTreatyRater::rateDiscount(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.DISCOUNT", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectTreatyRater::rateDiscountForTerm(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.DISCOUNTFORTERM", 1.25);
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

double IberiaProjectTreatyRater::rateExcessForTerm(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.EXCESSFORTERM", 1.10);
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

double IberiaProjectTreatyRater::rateCommission(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.COMMISSION", 0.95);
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

double IberiaProjectTreatyRater::rateLoading(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.LOADING", 0.85);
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

double IberiaProjectTreatyRater::rateLevyByClass(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.LEVYBYCLASS", 1.00);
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

double IberiaProjectTreatyRater::rateLevyByAge(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.LEVYBYAGE", 0.95);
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

double IberiaProjectTreatyRater::rateLevyByRoute(const IberiaProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_TREATY.LEVYBYROUTE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
