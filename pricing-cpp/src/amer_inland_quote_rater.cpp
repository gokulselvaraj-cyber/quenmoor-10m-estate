// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_inland_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerInlandQuoteRater::AmerInlandQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer inland quote");
    }
}

double AmerInlandQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerInlandQuoteRater::baseRate(const AmerInlandQuoteInput& in) const {
    const double rate = lookup("AMER_INLAND_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerInlandQuoteRater::validate(const AmerInlandQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerInlandQuoteRater::rateExcessByClass(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.EXCESSBYCLASS", 1.25);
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

double AmerInlandQuoteRater::rateLevyForPeril(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.LEVYFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandQuoteRater::rateBrokerageByClass(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.BROKERAGEBYCLASS", 1.10);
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

double AmerInlandQuoteRater::rateCommissionForTerm(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.COMMISSIONFORTERM", 1.00);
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

double AmerInlandQuoteRater::rateLoadingForPeril(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.LOADINGFORPERIL", 0.95);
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

double AmerInlandQuoteRater::rateReserveByClass(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.RESERVEBYCLASS", 0.95);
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

double AmerInlandQuoteRater::rateLoadingByClass(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.LOADINGBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandQuoteRater::rateLevyForTerm(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.LEVYFORTERM", 0.85);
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

double AmerInlandQuoteRater::rateCommissionByRoute(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.COMMISSIONBYROUTE", 1.10);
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

double AmerInlandQuoteRater::rateBrokerageByRoute(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.BROKERAGEBYROUTE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandQuoteRater::rateExcessByRoute(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.EXCESSBYROUTE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandQuoteRater::rateBrokerageForTerm(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.BROKERAGEFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerInlandQuoteRater::rateLoadingByAge(const AmerInlandQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_INLAND_QUOTE.LOADINGBYAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
