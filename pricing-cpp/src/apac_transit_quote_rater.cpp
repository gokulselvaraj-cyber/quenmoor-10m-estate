// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitQuoteRater::ApacTransitQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit quote");
    }
}

double ApacTransitQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitQuoteRater::baseRate(const ApacTransitQuoteInput& in) const {
    const double rate = lookup("APAC_TRANSIT_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacTransitQuoteRater::validate(const ApacTransitQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacTransitQuoteRater::rateLevyByRoute(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.LEVYBYROUTE", 0.95);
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

double ApacTransitQuoteRater::rateCommissionByRoute(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.COMMISSIONBYROUTE", 1.00);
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

double ApacTransitQuoteRater::rateReserveForPeril(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.RESERVEFORPERIL", 1.25);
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

double ApacTransitQuoteRater::rateDiscountForPeril(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.DISCOUNTFORPERIL", 0.85);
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

double ApacTransitQuoteRater::rateDiscountByClass(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.DISCOUNTBYCLASS", 0.85);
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

double ApacTransitQuoteRater::rateLoadingByClass(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.LOADINGBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitQuoteRater::rateSurchargeForPeril(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.SURCHARGEFORPERIL", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitQuoteRater::rateBrokerageByRoute(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.BROKERAGEBYROUTE", 0.95);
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

double ApacTransitQuoteRater::rateExcessByRoute(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.EXCESSBYROUTE", 1.00);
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

double ApacTransitQuoteRater::rateExcess(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.EXCESS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitQuoteRater::rateReserveByClass(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.RESERVEBYCLASS", 1.25);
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

double ApacTransitQuoteRater::rateSurchargeForTerm(const ApacTransitQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_QUOTE.SURCHARGEFORTERM", 1.10);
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
