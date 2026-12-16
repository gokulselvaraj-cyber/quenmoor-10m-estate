// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoTariffRater::IberiaCargoTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo tariff");
    }
}

double IberiaCargoTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoTariffRater::baseRate(const IberiaCargoTariffInput& in) const {
    const double rate = lookup("IBERIA_CARGO_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> IberiaCargoTariffRater::validate(const IberiaCargoTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaCargoTariffRater::rateExcessForPeril(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.EXCESSFORPERIL", 0.85);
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

double IberiaCargoTariffRater::rateCommissionForPeril(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.COMMISSIONFORPERIL", 0.95);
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

double IberiaCargoTariffRater::rateSurchargeByClass(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.SURCHARGEBYCLASS", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTariffRater::rateDiscountForTerm(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.DISCOUNTFORTERM", 0.85);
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

double IberiaCargoTariffRater::rateExcessForTerm(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.EXCESSFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTariffRater::rateBrokerageForTerm(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.BROKERAGEFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTariffRater::rateSurchargeForTerm(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.SURCHARGEFORTERM", 1.00);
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

double IberiaCargoTariffRater::rateBrokerage(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.BROKERAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTariffRater::rateLevy(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.LEVY", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoTariffRater::rateReserveByRoute(const IberiaCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_TARIFF.RESERVEBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
