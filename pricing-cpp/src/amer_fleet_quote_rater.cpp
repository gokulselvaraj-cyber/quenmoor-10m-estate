// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetQuoteRater::AmerFleetQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet quote");
    }
}

double AmerFleetQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetQuoteRater::baseRate(const AmerFleetQuoteInput& in) const {
    const double rate = lookup("AMER_FLEET_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerFleetQuoteRater::validate(const AmerFleetQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerFleetQuoteRater::rateBrokerageForPeril(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.BROKERAGEFORPERIL", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateExcessByRoute(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.EXCESSBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateCommission(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.COMMISSION", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateDiscountForTerm(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.DISCOUNTFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateCommissionForPeril(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.COMMISSIONFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateBrokerage(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.BROKERAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateReserveByAge(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.RESERVEBYAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateReserveForPeril(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.RESERVEFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateLoading(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.LOADING", 1.25);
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

double AmerFleetQuoteRater::rateLoadingForPeril(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.LOADINGFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateCommissionByClass(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.COMMISSIONBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetQuoteRater::rateCommissionByRoute(const AmerFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_QUOTE.COMMISSIONBYROUTE", 1.00);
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

}  // namespace qnm::pricing
