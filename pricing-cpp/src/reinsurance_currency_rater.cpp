// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceCurrencyRater::ReinsuranceCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance currency");
    }
}

double ReinsuranceCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceCurrencyRater::baseRate(const ReinsuranceCurrencyInput& in) const {
    const double rate = lookup("REINSURANCE_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ReinsuranceCurrencyRater::validate(const ReinsuranceCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ReinsuranceCurrencyRater::rateReserveByRoute(const ReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CURRENCY.RESERVEBYROUTE", 1.25);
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

double ReinsuranceCurrencyRater::rateReserveForTerm(const ReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CURRENCY.RESERVEFORTERM", 0.85);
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

double ReinsuranceCurrencyRater::rateSurchargeByAge(const ReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CURRENCY.SURCHARGEBYAGE", 1.00);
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

double ReinsuranceCurrencyRater::rateDiscountByClass(const ReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CURRENCY.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCurrencyRater::rateLevyByClass(const ReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CURRENCY.LEVYBYCLASS", 0.85);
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

double ReinsuranceCurrencyRater::rateBrokerageByRoute(const ReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CURRENCY.BROKERAGEBYROUTE", 1.25);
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

double ReinsuranceCurrencyRater::rateCommissionByAge(const ReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CURRENCY.COMMISSIONBYAGE", 1.25);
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

double ReinsuranceCurrencyRater::rateBrokerageForTerm(const ReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CURRENCY.BROKERAGEFORTERM", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCurrencyRater::rateCommission(const ReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CURRENCY.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
