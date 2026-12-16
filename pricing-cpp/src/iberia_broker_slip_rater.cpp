// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerSlipRater::IberiaBrokerSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker slip");
    }
}

double IberiaBrokerSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerSlipRater::baseRate(const IberiaBrokerSlipInput& in) const {
    const double rate = lookup("IBERIA_BROKER_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaBrokerSlipRater::validate(const IberiaBrokerSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double IberiaBrokerSlipRater::rateCommissionByClass(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.COMMISSIONBYCLASS", 1.00);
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

double IberiaBrokerSlipRater::rateDiscountForTerm(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSlipRater::rateExcessByClass(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.EXCESSBYCLASS", 0.95);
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

double IberiaBrokerSlipRater::rateBrokerageForTerm(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.BROKERAGEFORTERM", 1.25);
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

double IberiaBrokerSlipRater::rateExcessForPeril(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.EXCESSFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSlipRater::rateBrokerage(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.BROKERAGE", 1.00);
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

double IberiaBrokerSlipRater::rateExcess(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.EXCESS", 1.25);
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

double IberiaBrokerSlipRater::rateReserve(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.RESERVE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSlipRater::rateBrokerageByAge(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.BROKERAGEBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerSlipRater::rateSurchargeForPeril(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.SURCHARGEFORPERIL", 1.25);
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

double IberiaBrokerSlipRater::rateLoadingForPeril(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.LOADINGFORPERIL", 1.25);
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

double IberiaBrokerSlipRater::rateExcessByRoute(const IberiaBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_SLIP.EXCESSBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
