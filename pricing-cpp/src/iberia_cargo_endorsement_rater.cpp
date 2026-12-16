// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoEndorsementRater::IberiaCargoEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo endorsement");
    }
}

double IberiaCargoEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoEndorsementRater::baseRate(const IberiaCargoEndorsementInput& in) const {
    const double rate = lookup("IBERIA_CARGO_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaCargoEndorsementRater::validate(const IberiaCargoEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double IberiaCargoEndorsementRater::rateExcessByClass(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.EXCESSBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateCommissionForPeril(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.COMMISSIONFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateLevyForTerm(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.LEVYFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateLevy(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.LEVY", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateSurchargeForPeril(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateLevyByClass(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.LEVYBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateDiscountByClass(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateBrokerageByRoute(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.BROKERAGEBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateDiscountForTerm(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.DISCOUNTFORTERM", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateBrokerageByAge(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.BROKERAGEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoEndorsementRater::rateSurchargeByAge(const IberiaCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ENDORSEMENT.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
