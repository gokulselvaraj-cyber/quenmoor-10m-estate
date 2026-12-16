// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoAdjusterRater::IberiaCargoAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo adjuster");
    }
}

double IberiaCargoAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoAdjusterRater::baseRate(const IberiaCargoAdjusterInput& in) const {
    const double rate = lookup("IBERIA_CARGO_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaCargoAdjusterRater::validate(const IberiaCargoAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double IberiaCargoAdjusterRater::rateBrokerageByClass(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.BROKERAGEBYCLASS", 1.10);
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

double IberiaCargoAdjusterRater::rateExcessForTerm(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.EXCESSFORTERM", 1.00);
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

double IberiaCargoAdjusterRater::rateSurcharge(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.SURCHARGE", 0.95);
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

double IberiaCargoAdjusterRater::rateReserve(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.RESERVE", 0.85);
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

double IberiaCargoAdjusterRater::rateSurchargeForTerm(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.SURCHARGEFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAdjusterRater::rateLevy(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.LEVY", 1.25);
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

double IberiaCargoAdjusterRater::rateLoadingForTerm(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.LOADINGFORTERM", 0.85);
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

double IberiaCargoAdjusterRater::rateExcessByRoute(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.EXCESSBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAdjusterRater::rateCommissionByAge(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.COMMISSIONBYAGE", 0.85);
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

double IberiaCargoAdjusterRater::rateLevyByRoute(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.LEVYBYROUTE", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAdjusterRater::rateReserveByClass(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.RESERVEBYCLASS", 0.95);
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

double IberiaCargoAdjusterRater::rateSurchargeByAge(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.SURCHARGEBYAGE", 1.10);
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

double IberiaCargoAdjusterRater::rateReserveByRoute(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.RESERVEBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoAdjusterRater::rateLevyForTerm(const IberiaCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_ADJUSTER.LEVYFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
