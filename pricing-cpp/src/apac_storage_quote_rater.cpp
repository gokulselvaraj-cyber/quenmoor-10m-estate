// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageQuoteRater::ApacStorageQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage quote");
    }
}

double ApacStorageQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageQuoteRater::baseRate(const ApacStorageQuoteInput& in) const {
    const double rate = lookup("APAC_STORAGE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacStorageQuoteRater::validate(const ApacStorageQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacStorageQuoteRater::rateReserve(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.RESERVE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageQuoteRater::rateLevyForTerm(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.LEVYFORTERM", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageQuoteRater::rateLoadingByClass(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.LOADINGBYCLASS", 1.10);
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

double ApacStorageQuoteRater::rateReserveForTerm(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.RESERVEFORTERM", 1.10);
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

double ApacStorageQuoteRater::rateCommissionByRoute(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageQuoteRater::rateSurchargeByAge(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.SURCHARGEBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageQuoteRater::rateSurchargeForTerm(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.SURCHARGEFORTERM", 0.95);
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

double ApacStorageQuoteRater::rateLevyForPeril(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.LEVYFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageQuoteRater::rateLoadingForTerm(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.LOADINGFORTERM", 1.25);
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

double ApacStorageQuoteRater::rateReserveByRoute(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.RESERVEBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageQuoteRater::rateSurchargeByRoute(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageQuoteRater::rateBrokerageByRoute(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.BROKERAGEBYROUTE", 1.10);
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

double ApacStorageQuoteRater::rateReserveByAge(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.RESERVEBYAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageQuoteRater::rateDiscountForPeril(const ApacStorageQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_QUOTE.DISCOUNTFORPERIL", 0.85);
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

}  // namespace qnm::pricing
