// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceCurrencyRater::EmeaReinsuranceCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance currency");
    }
}

double EmeaReinsuranceCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceCurrencyRater::baseRate(const EmeaReinsuranceCurrencyInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaReinsuranceCurrencyRater::validate(const EmeaReinsuranceCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaReinsuranceCurrencyRater::rateLevyByAge(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.LEVYBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCurrencyRater::rateExcessByRoute(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.EXCESSBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCurrencyRater::rateBrokerageForPeril(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.BROKERAGEFORPERIL", 1.00);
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

double EmeaReinsuranceCurrencyRater::rateCommissionByClass(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.COMMISSIONBYCLASS", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCurrencyRater::rateSurchargeForTerm(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.SURCHARGEFORTERM", 1.00);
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

double EmeaReinsuranceCurrencyRater::rateBrokerageByClass(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.BROKERAGEBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCurrencyRater::rateDiscountByAge(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.DISCOUNTBYAGE", 0.85);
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

double EmeaReinsuranceCurrencyRater::rateDiscountByClass(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCurrencyRater::rateLevy(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.LEVY", 1.25);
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

double EmeaReinsuranceCurrencyRater::rateLoadingForTerm(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCurrencyRater::rateExcessForTerm(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.EXCESSFORTERM", 1.00);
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

double EmeaReinsuranceCurrencyRater::rateReserveByAge(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.RESERVEBYAGE", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCurrencyRater::rateBrokerageByAge(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.BROKERAGEBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCurrencyRater::rateCommissionByAge(const EmeaReinsuranceCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_CURRENCY.COMMISSIONBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
