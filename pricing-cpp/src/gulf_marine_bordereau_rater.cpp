// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineBordereauRater::GulfMarineBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine bordereau");
    }
}

double GulfMarineBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineBordereauRater::baseRate(const GulfMarineBordereauInput& in) const {
    const double rate = lookup("GULF_MARINE_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfMarineBordereauRater::validate(const GulfMarineBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double GulfMarineBordereauRater::rateCommissionByRoute(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.COMMISSIONBYROUTE", 0.95);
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

double GulfMarineBordereauRater::rateCommissionForTerm(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.COMMISSIONFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineBordereauRater::rateBrokerageByAge(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.BROKERAGEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineBordereauRater::rateBrokerageByClass(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.BROKERAGEBYCLASS", 0.85);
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

double GulfMarineBordereauRater::rateCommissionForPeril(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.COMMISSIONFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineBordereauRater::rateSurchargeForPeril(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.SURCHARGEFORPERIL", 1.10);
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

double GulfMarineBordereauRater::rateCommissionByAge(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.COMMISSIONBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineBordereauRater::rateExcessByClass(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.EXCESSBYCLASS", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineBordereauRater::rateBrokerageForTerm(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.BROKERAGEFORTERM", 0.95);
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

double GulfMarineBordereauRater::rateDiscountByAge(const GulfMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_BORDEREAU.DISCOUNTBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
