// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreCessionRater::GulfOffshoreCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore cession");
    }
}

double GulfOffshoreCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreCessionRater::baseRate(const GulfOffshoreCessionInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfOffshoreCessionRater::validate(const GulfOffshoreCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double GulfOffshoreCessionRater::rateCommissionByAge(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.COMMISSIONBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateReserveByAge(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.RESERVEBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateSurchargeByRoute(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateLoadingForPeril(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.LOADINGFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateCommissionForPeril(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.COMMISSIONFORPERIL", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateDiscountByClass(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.DISCOUNTBYCLASS", 1.00);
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

double GulfOffshoreCessionRater::rateLevy(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.LEVY", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateSurchargeByAge(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.SURCHARGEBYAGE", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateExcessForPeril(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.EXCESSFORPERIL", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateLevyForTerm(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.LEVYFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateDiscountForTerm(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.DISCOUNTFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateExcess(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.EXCESS", 1.00);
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

double GulfOffshoreCessionRater::rateExcessByAge(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.EXCESSBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreCessionRater::rateExcessByClass(const GulfOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CESSION.EXCESSBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
