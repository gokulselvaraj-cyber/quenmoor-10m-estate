// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitQuoteRater::TransitQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit quote");
    }
}

double TransitQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitQuoteRater::baseRate(const TransitQuoteInput& in) const {
    const double rate = lookup("TRANSIT_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> TransitQuoteRater::validate(const TransitQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double TransitQuoteRater::rateBrokerageByClass(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.BROKERAGEBYCLASS", 1.10);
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

double TransitQuoteRater::rateBrokerageForTerm(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.BROKERAGEFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitQuoteRater::rateCommissionByAge(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.COMMISSIONBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitQuoteRater::rateLevyByAge(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.LEVYBYAGE", 1.25);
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

double TransitQuoteRater::rateDiscountByClass(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.DISCOUNTBYCLASS", 1.00);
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

double TransitQuoteRater::rateReserveForPeril(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.RESERVEFORPERIL", 0.85);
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

double TransitQuoteRater::rateSurcharge(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.SURCHARGE", 0.95);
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

double TransitQuoteRater::rateLoadingByClass(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.LOADINGBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitQuoteRater::rateExcessForPeril(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.EXCESSFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitQuoteRater::rateExcessByRoute(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.EXCESSBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitQuoteRater::rateBrokerage(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.BROKERAGE", 1.10);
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

double TransitQuoteRater::rateReserve(const TransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_QUOTE.RESERVE", 1.10);
    if (in.priority > 1000000) {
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
