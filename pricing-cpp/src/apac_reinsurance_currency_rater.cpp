// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceCurrencyRater::ApacReinsuranceCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance currency");
    }
}

double ApacReinsuranceCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceCurrencyRater::baseRate(const ApacReinsuranceCurrencyInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacReinsuranceCurrencyRater::validate(const ApacReinsuranceCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacReinsuranceCurrencyRater::rateBrokerageByRoute(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.BROKERAGEBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCurrencyRater::rateReserveForPeril(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCurrencyRater::rateLoadingByClass(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.LOADINGBYCLASS", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCurrencyRater::rateExcessByRoute(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.EXCESSBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCurrencyRater::rateLevyByRoute(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.LEVYBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCurrencyRater::rateExcessByAge(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.EXCESSBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCurrencyRater::rateLoadingForPeril(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.LOADINGFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCurrencyRater::rateDiscountForPeril(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.DISCOUNTFORPERIL", 1.25);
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

double ApacReinsuranceCurrencyRater::rateCommission(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.COMMISSION", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCurrencyRater::rateBrokerageByAge(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.BROKERAGEBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCurrencyRater::rateDiscount(const ApacReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CURRENCY.DISCOUNT", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
