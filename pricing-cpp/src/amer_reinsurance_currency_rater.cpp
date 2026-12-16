// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceCurrencyRater::AmerReinsuranceCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance currency");
    }
}

double AmerReinsuranceCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceCurrencyRater::baseRate(const AmerReinsuranceCurrencyInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerReinsuranceCurrencyRater::validate(const AmerReinsuranceCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double AmerReinsuranceCurrencyRater::rateReserveForPeril(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.RESERVEFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCurrencyRater::rateBrokerageByAge(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.BROKERAGEBYAGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCurrencyRater::rateReserveByAge(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.RESERVEBYAGE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCurrencyRater::rateReserve(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.RESERVE", 1.00);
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

double AmerReinsuranceCurrencyRater::rateLevyByClass(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.LEVYBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCurrencyRater::rateSurchargeByAge(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.SURCHARGEBYAGE", 1.00);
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

double AmerReinsuranceCurrencyRater::rateCommissionForPeril(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.COMMISSIONFORPERIL", 0.95);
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

double AmerReinsuranceCurrencyRater::rateSurcharge(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.SURCHARGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCurrencyRater::rateLevyByAge(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.LEVYBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCurrencyRater::rateExcessByClass(const AmerReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CURRENCY.EXCESSBYCLASS", 1.00);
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

}  // namespace qnm::pricing
