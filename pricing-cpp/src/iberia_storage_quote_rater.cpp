// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageQuoteRater::IberiaStorageQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage quote");
    }
}

double IberiaStorageQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageQuoteRater::baseRate(const IberiaStorageQuoteInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaStorageQuoteRater::validate(const IberiaStorageQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaStorageQuoteRater::rateLoadingByRoute(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.LOADINGBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageQuoteRater::rateReserveByAge(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.RESERVEBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageQuoteRater::rateLoadingForTerm(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageQuoteRater::rateReserveForTerm(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.RESERVEFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageQuoteRater::rateDiscountForPeril(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageQuoteRater::rateSurchargeByClass(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.SURCHARGEBYCLASS", 0.95);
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

double IberiaStorageQuoteRater::rateLoading(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.LOADING", 0.95);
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

double IberiaStorageQuoteRater::rateBrokerage(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.BROKERAGE", 1.10);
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

double IberiaStorageQuoteRater::rateDiscount(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.DISCOUNT", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageQuoteRater::rateBrokerageByAge(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.BROKERAGEBYAGE", 1.00);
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

double IberiaStorageQuoteRater::rateReserveForPeril(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.RESERVEFORPERIL", 1.25);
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

double IberiaStorageQuoteRater::rateLevyForTerm(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.LEVYFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageQuoteRater::rateBrokerageByClass(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.BROKERAGEBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageQuoteRater::rateExcess(const IberiaStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_QUOTE.EXCESS", 1.10);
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

}  // namespace qnm::pricing
