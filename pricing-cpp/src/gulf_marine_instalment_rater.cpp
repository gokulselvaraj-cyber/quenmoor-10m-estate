// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineInstalmentRater::GulfMarineInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine instalment");
    }
}

double GulfMarineInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineInstalmentRater::baseRate(const GulfMarineInstalmentInput& in) const {
    const double rate = lookup("GULF_MARINE_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfMarineInstalmentRater::validate(const GulfMarineInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double GulfMarineInstalmentRater::rateDiscountForTerm(const GulfMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSTALMENT.DISCOUNTFORTERM", 1.00);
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

double GulfMarineInstalmentRater::rateReserveByAge(const GulfMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSTALMENT.RESERVEBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInstalmentRater::rateSurchargeForTerm(const GulfMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSTALMENT.SURCHARGEFORTERM", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInstalmentRater::rateDiscount(const GulfMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSTALMENT.DISCOUNT", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInstalmentRater::rateCommissionForPeril(const GulfMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSTALMENT.COMMISSIONFORPERIL", 0.95);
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

double GulfMarineInstalmentRater::rateExcessByClass(const GulfMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSTALMENT.EXCESSBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineInstalmentRater::rateBrokerage(const GulfMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSTALMENT.BROKERAGE", 0.95);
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

double GulfMarineInstalmentRater::rateBrokerageForPeril(const GulfMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSTALMENT.BROKERAGEFORPERIL", 0.95);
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

double GulfMarineInstalmentRater::rateCommissionForTerm(const GulfMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_INSTALMENT.COMMISSIONFORTERM", 1.25);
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

}  // namespace qnm::pricing
