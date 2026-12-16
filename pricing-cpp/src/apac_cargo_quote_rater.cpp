// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoQuoteRater::ApacCargoQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo quote");
    }
}

double ApacCargoQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoQuoteRater::baseRate(const ApacCargoQuoteInput& in) const {
    const double rate = lookup("APAC_CARGO_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacCargoQuoteRater::validate(const ApacCargoQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacCargoQuoteRater::rateSurcharge(const ApacCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_QUOTE.SURCHARGE", 1.00);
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

double ApacCargoQuoteRater::rateReserveForTerm(const ApacCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_QUOTE.RESERVEFORTERM", 0.95);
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

double ApacCargoQuoteRater::rateCommissionByRoute(const ApacCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_QUOTE.COMMISSIONBYROUTE", 0.85);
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

double ApacCargoQuoteRater::rateSurchargeByRoute(const ApacCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_QUOTE.SURCHARGEBYROUTE", 0.95);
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

double ApacCargoQuoteRater::rateCommissionByAge(const ApacCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_QUOTE.COMMISSIONBYAGE", 0.85);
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

double ApacCargoQuoteRater::rateBrokerageByRoute(const ApacCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_QUOTE.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoQuoteRater::rateLoadingForPeril(const ApacCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_QUOTE.LOADINGFORPERIL", 1.00);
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

double ApacCargoQuoteRater::rateReserveByAge(const ApacCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_QUOTE.RESERVEBYAGE", 0.85);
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

double ApacCargoQuoteRater::rateDiscountForTerm(const ApacCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_QUOTE.DISCOUNTFORTERM", 1.00);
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

}  // namespace qnm::pricing
