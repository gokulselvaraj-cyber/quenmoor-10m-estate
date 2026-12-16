// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoInsuredRater::CargoInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo insured");
    }
}

double CargoInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoInsuredRater::baseRate(const CargoInsuredInput& in) const {
    const double rate = lookup("CARGO_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> CargoInsuredRater::validate(const CargoInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double CargoInsuredRater::rateSurchargeByRoute(const CargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSURED.SURCHARGEBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInsuredRater::rateExcessForPeril(const CargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSURED.EXCESSFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInsuredRater::rateLoadingByClass(const CargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSURED.LOADINGBYCLASS", 0.85);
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

double CargoInsuredRater::rateExcessByAge(const CargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSURED.EXCESSBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInsuredRater::rateDiscountByRoute(const CargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSURED.DISCOUNTBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInsuredRater::rateSurchargeByClass(const CargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSURED.SURCHARGEBYCLASS", 1.10);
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

double CargoInsuredRater::rateReserveByRoute(const CargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSURED.RESERVEBYROUTE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInsuredRater::rateLoadingForTerm(const CargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSURED.LOADINGFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoInsuredRater::rateCommissionForPeril(const CargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_INSURED.COMMISSIONFORPERIL", 1.25);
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

}  // namespace qnm::pricing
