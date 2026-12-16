// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoTariffRater::AmerCargoTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo tariff");
    }
}

double AmerCargoTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoTariffRater::baseRate(const AmerCargoTariffInput& in) const {
    const double rate = lookup("AMER_CARGO_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerCargoTariffRater::validate(const AmerCargoTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerCargoTariffRater::rateLevyByAge(const AmerCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TARIFF.LEVYBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTariffRater::rateDiscountByAge(const AmerCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TARIFF.DISCOUNTBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTariffRater::rateCommissionByClass(const AmerCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TARIFF.COMMISSIONBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTariffRater::rateLoadingByClass(const AmerCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TARIFF.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTariffRater::rateLevyForPeril(const AmerCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TARIFF.LEVYFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTariffRater::rateLevyForTerm(const AmerCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TARIFF.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTariffRater::rateLoadingForTerm(const AmerCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TARIFF.LOADINGFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTariffRater::rateCommissionByAge(const AmerCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TARIFF.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoTariffRater::rateDiscount(const AmerCargoTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_TARIFF.DISCOUNT", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
