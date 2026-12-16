// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoCommissionRater::IberiaCargoCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo commission");
    }
}

double IberiaCargoCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoCommissionRater::baseRate(const IberiaCargoCommissionInput& in) const {
    const double rate = lookup("IBERIA_CARGO_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaCargoCommissionRater::validate(const IberiaCargoCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaCargoCommissionRater::rateBrokerageByAge(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.BROKERAGEBYAGE", 0.85);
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

double IberiaCargoCommissionRater::rateLevyForPeril(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.LEVYFORPERIL", 1.10);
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

double IberiaCargoCommissionRater::rateExcess(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.EXCESS", 0.95);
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

double IberiaCargoCommissionRater::rateLoadingByRoute(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.LOADINGBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoCommissionRater::rateSurchargeByRoute(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.SURCHARGEBYROUTE", 1.25);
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

double IberiaCargoCommissionRater::rateCommissionByAge(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.COMMISSIONBYAGE", 0.85);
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

double IberiaCargoCommissionRater::rateCommissionForTerm(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.COMMISSIONFORTERM", 0.85);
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

double IberiaCargoCommissionRater::rateDiscount(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.DISCOUNT", 1.25);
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

double IberiaCargoCommissionRater::rateSurchargeByAge(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.SURCHARGEBYAGE", 0.95);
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

double IberiaCargoCommissionRater::rateSurchargeForPeril(const IberiaCargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_COMMISSION.SURCHARGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
