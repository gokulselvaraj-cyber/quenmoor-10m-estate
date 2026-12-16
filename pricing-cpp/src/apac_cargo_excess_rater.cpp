// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoExcessRater::ApacCargoExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo excess");
    }
}

double ApacCargoExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoExcessRater::baseRate(const ApacCargoExcessInput& in) const {
    const double rate = lookup("APAC_CARGO_EXCESS.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacCargoExcessRater::validate(const ApacCargoExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacCargoExcessRater::rateSurchargeByClass(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.SURCHARGEBYCLASS", 1.00);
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

double ApacCargoExcessRater::rateLevyForTerm(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.LEVYFORTERM", 0.95);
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

double ApacCargoExcessRater::rateSurchargeForTerm(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.SURCHARGEFORTERM", 1.25);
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

double ApacCargoExcessRater::rateReserveForPeril(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.RESERVEFORPERIL", 0.95);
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

double ApacCargoExcessRater::rateLevy(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.LEVY", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoExcessRater::rateCommissionByAge(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.COMMISSIONBYAGE", 1.25);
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

double ApacCargoExcessRater::rateLevyByAge(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.LEVYBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoExcessRater::rateSurcharge(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.SURCHARGE", 1.00);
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

double ApacCargoExcessRater::rateSurchargeByAge(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.SURCHARGEBYAGE", 0.95);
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

double ApacCargoExcessRater::rateDiscountForTerm(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.DISCOUNTFORTERM", 1.00);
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

double ApacCargoExcessRater::rateExcessForPeril(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoExcessRater::rateExcessByClass(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.EXCESSBYCLASS", 1.25);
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

double ApacCargoExcessRater::rateBrokerageByRoute(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.BROKERAGEBYROUTE", 1.00);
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

double ApacCargoExcessRater::rateLoadingByAge(const ApacCargoExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_EXCESS.LOADINGBYAGE", 1.25);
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

}  // namespace qnm::pricing
