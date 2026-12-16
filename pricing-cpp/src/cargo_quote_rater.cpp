// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoQuoteRater::CargoQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo quote");
    }
}

double CargoQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoQuoteRater::baseRate(const CargoQuoteInput& in) const {
    const double rate = lookup("CARGO_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> CargoQuoteRater::validate(const CargoQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double CargoQuoteRater::rateLoadingForPeril(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.LOADINGFORPERIL", 1.25);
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

double CargoQuoteRater::rateReserveByAge(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.RESERVEBYAGE", 1.10);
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

double CargoQuoteRater::rateExcessByRoute(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.EXCESSBYROUTE", 1.10);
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

double CargoQuoteRater::rateBrokerageForTerm(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.BROKERAGEFORTERM", 0.95);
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

double CargoQuoteRater::rateCommissionByAge(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.COMMISSIONBYAGE", 0.95);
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

double CargoQuoteRater::rateExcessByClass(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.EXCESSBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoQuoteRater::rateBrokerageForPeril(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.BROKERAGEFORPERIL", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoQuoteRater::rateLevyByClass(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.LEVYBYCLASS", 1.10);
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

double CargoQuoteRater::rateSurcharge(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.SURCHARGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoQuoteRater::rateDiscountByRoute(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.DISCOUNTBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoQuoteRater::rateCommissionByClass(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.COMMISSIONBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoQuoteRater::rateLevyByAge(const CargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_QUOTE.LEVYBYAGE", 1.25);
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

}  // namespace qnm::pricing
