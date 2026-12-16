// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoCurrencyRater::CargoCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo currency");
    }
}

double CargoCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoCurrencyRater::baseRate(const CargoCurrencyInput& in) const {
    const double rate = lookup("CARGO_CURRENCY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> CargoCurrencyRater::validate(const CargoCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double CargoCurrencyRater::rateDiscountForPeril(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.DISCOUNTFORPERIL", 0.95);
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

double CargoCurrencyRater::rateSurchargeForTerm(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.SURCHARGEFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCurrencyRater::rateCommissionByAge(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.COMMISSIONBYAGE", 0.95);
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

double CargoCurrencyRater::rateLoadingForPeril(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.LOADINGFORPERIL", 1.10);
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

double CargoCurrencyRater::rateBrokerageForTerm(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.BROKERAGEFORTERM", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCurrencyRater::rateExcessByClass(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.EXCESSBYCLASS", 0.85);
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

double CargoCurrencyRater::rateSurchargeByRoute(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.SURCHARGEBYROUTE", 0.95);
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

double CargoCurrencyRater::rateBrokerageByAge(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.BROKERAGEBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCurrencyRater::rateDiscountByClass(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.DISCOUNTBYCLASS", 0.85);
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

double CargoCurrencyRater::rateReserveForPeril(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.RESERVEFORPERIL", 1.00);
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

double CargoCurrencyRater::rateReserveByClass(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.RESERVEBYCLASS", 1.25);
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

double CargoCurrencyRater::rateCommissionByRoute(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.COMMISSIONBYROUTE", 1.10);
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

double CargoCurrencyRater::rateLoadingByAge(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.LOADINGBYAGE", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCurrencyRater::rateBrokerageForPeril(const CargoCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CURRENCY.BROKERAGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
