// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineTreatyRater::IberiaMarineTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine treaty");
    }
}

double IberiaMarineTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineTreatyRater::baseRate(const IberiaMarineTreatyInput& in) const {
    const double rate = lookup("IBERIA_MARINE_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaMarineTreatyRater::validate(const IberiaMarineTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaMarineTreatyRater::rateReserveByClass(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.RESERVEBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTreatyRater::rateSurchargeByRoute(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.SURCHARGEBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTreatyRater::rateBrokerageByClass(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.BROKERAGEBYCLASS", 0.95);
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

double IberiaMarineTreatyRater::rateLevyForTerm(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.LEVYFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTreatyRater::rateReserveByRoute(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.RESERVEBYROUTE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTreatyRater::rateDiscount(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.DISCOUNT", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTreatyRater::rateReserveByAge(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.RESERVEBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTreatyRater::rateReserveForTerm(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.RESERVEFORTERM", 0.85);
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

double IberiaMarineTreatyRater::rateExcessForPeril(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.EXCESSFORPERIL", 1.25);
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

double IberiaMarineTreatyRater::rateSurcharge(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.SURCHARGE", 0.95);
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

double IberiaMarineTreatyRater::rateLevyByClass(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.LEVYBYCLASS", 0.95);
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

double IberiaMarineTreatyRater::rateBrokerageForTerm(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.BROKERAGEFORTERM", 1.00);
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

double IberiaMarineTreatyRater::rateCommissionForPeril(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.COMMISSIONFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTreatyRater::rateDiscountByAge(const IberiaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TREATY.DISCOUNTBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
