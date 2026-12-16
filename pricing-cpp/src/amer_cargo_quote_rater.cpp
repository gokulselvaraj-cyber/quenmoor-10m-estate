// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoQuoteRater::AmerCargoQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo quote");
    }
}

double AmerCargoQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoQuoteRater::baseRate(const AmerCargoQuoteInput& in) const {
    const double rate = lookup("AMER_CARGO_QUOTE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerCargoQuoteRater::validate(const AmerCargoQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerCargoQuoteRater::rateExcessForPeril(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.EXCESSFORPERIL", 1.00);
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

double AmerCargoQuoteRater::rateDiscount(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.DISCOUNT", 1.25);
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

double AmerCargoQuoteRater::rateLoading(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.LOADING", 1.00);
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

double AmerCargoQuoteRater::rateCommissionByClass(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.COMMISSIONBYCLASS", 1.00);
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

double AmerCargoQuoteRater::rateReserveForPeril(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.RESERVEFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoQuoteRater::rateSurchargeForTerm(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.SURCHARGEFORTERM", 1.00);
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

double AmerCargoQuoteRater::rateLoadingForTerm(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.LOADINGFORTERM", 1.10);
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

double AmerCargoQuoteRater::rateSurcharge(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.SURCHARGE", 0.95);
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

double AmerCargoQuoteRater::rateReserveForTerm(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.RESERVEFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoQuoteRater::rateLevyForTerm(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.LEVYFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoQuoteRater::rateSurchargeByClass(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.SURCHARGEBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoQuoteRater::rateBrokerageByClass(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.BROKERAGEBYCLASS", 0.85);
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

double AmerCargoQuoteRater::rateReserveByClass(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.RESERVEBYCLASS", 1.10);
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

double AmerCargoQuoteRater::rateCommission(const AmerCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_QUOTE.COMMISSION", 1.25);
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

}  // namespace qnm::pricing
