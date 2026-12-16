// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageCurrencyRater::ApacStorageCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage currency");
    }
}

double ApacStorageCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageCurrencyRater::baseRate(const ApacStorageCurrencyInput& in) const {
    const double rate = lookup("APAC_STORAGE_CURRENCY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacStorageCurrencyRater::validate(const ApacStorageCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacStorageCurrencyRater::rateBrokerageByRoute(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.BROKERAGEBYROUTE", 1.10);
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

double ApacStorageCurrencyRater::rateExcessForPeril(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.EXCESSFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCurrencyRater::rateCommissionForTerm(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.COMMISSIONFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCurrencyRater::rateSurchargeByRoute(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.SURCHARGEBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCurrencyRater::rateLevyByRoute(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.LEVYBYROUTE", 1.00);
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

double ApacStorageCurrencyRater::rateCommission(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.COMMISSION", 0.85);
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

double ApacStorageCurrencyRater::rateReserveByClass(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.RESERVEBYCLASS", 0.85);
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

double ApacStorageCurrencyRater::rateSurchargeForPeril(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.SURCHARGEFORPERIL", 1.00);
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

double ApacStorageCurrencyRater::rateLoadingByAge(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.LOADINGBYAGE", 1.00);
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

double ApacStorageCurrencyRater::rateDiscountByClass(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.DISCOUNTBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCurrencyRater::rateSurchargeForTerm(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.SURCHARGEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCurrencyRater::rateLoadingByRoute(const ApacStorageCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CURRENCY.LOADINGBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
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
