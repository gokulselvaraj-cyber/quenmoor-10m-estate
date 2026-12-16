// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineQuoteRater::ApacMarineQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine quote");
    }
}

double ApacMarineQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineQuoteRater::baseRate(const ApacMarineQuoteInput& in) const {
    const double rate = lookup("APAC_MARINE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacMarineQuoteRater::validate(const ApacMarineQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacMarineQuoteRater::rateDiscountByAge(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.DISCOUNTBYAGE", 0.85);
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

double ApacMarineQuoteRater::rateCommissionByAge(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.COMMISSIONBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineQuoteRater::rateSurchargeByAge(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.SURCHARGEBYAGE", 1.10);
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

double ApacMarineQuoteRater::rateLevy(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.LEVY", 1.10);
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

double ApacMarineQuoteRater::rateSurcharge(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.SURCHARGE", 1.25);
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

double ApacMarineQuoteRater::rateBrokerage(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.BROKERAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineQuoteRater::rateLevyForPeril(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.LEVYFORPERIL", 1.25);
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

double ApacMarineQuoteRater::rateReserveByRoute(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.RESERVEBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineQuoteRater::rateSurchargeByClass(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.SURCHARGEBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineQuoteRater::rateReserve(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.RESERVE", 1.10);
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

double ApacMarineQuoteRater::rateExcess(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.EXCESS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineQuoteRater::rateLevyByClass(const ApacMarineQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_QUOTE.LEVYBYCLASS", 1.25);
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

}  // namespace qnm::pricing
