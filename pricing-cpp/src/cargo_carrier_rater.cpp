// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoCarrierRater::CargoCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo carrier");
    }
}

double CargoCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoCarrierRater::baseRate(const CargoCarrierInput& in) const {
    const double rate = lookup("CARGO_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> CargoCarrierRater::validate(const CargoCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double CargoCarrierRater::rateCommission(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.COMMISSION", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCarrierRater::rateExcessByRoute(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.EXCESSBYROUTE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCarrierRater::rateLoadingForTerm(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.LOADINGFORTERM", 0.95);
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

double CargoCarrierRater::rateExcessForPeril(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.EXCESSFORPERIL", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCarrierRater::rateLevyForTerm(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.LEVYFORTERM", 0.95);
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

double CargoCarrierRater::rateBrokerageByAge(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.BROKERAGEBYAGE", 1.10);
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

double CargoCarrierRater::rateReserve(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.RESERVE", 0.85);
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

double CargoCarrierRater::rateDiscountByClass(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.DISCOUNTBYCLASS", 0.85);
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

double CargoCarrierRater::rateBrokerageByRoute(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.BROKERAGEBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCarrierRater::rateBrokerage(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.BROKERAGE", 0.95);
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

double CargoCarrierRater::rateExcessForTerm(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.EXCESSFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCarrierRater::rateLoadingForPeril(const CargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_CARRIER.LOADINGFORPERIL", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
