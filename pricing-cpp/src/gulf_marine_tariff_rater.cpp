// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineTariffRater::GulfMarineTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine tariff");
    }
}

double GulfMarineTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineTariffRater::baseRate(const GulfMarineTariffInput& in) const {
    const double rate = lookup("GULF_MARINE_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfMarineTariffRater::validate(const GulfMarineTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfMarineTariffRater::rateLevyByClass(const GulfMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_TARIFF.LEVYBYCLASS", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineTariffRater::rateBrokerageByAge(const GulfMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_TARIFF.BROKERAGEBYAGE", 1.00);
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

double GulfMarineTariffRater::rateExcessForTerm(const GulfMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_TARIFF.EXCESSFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineTariffRater::rateCommissionByClass(const GulfMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_TARIFF.COMMISSIONBYCLASS", 0.95);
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

double GulfMarineTariffRater::rateExcess(const GulfMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_TARIFF.EXCESS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineTariffRater::rateLoadingForTerm(const GulfMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_TARIFF.LOADINGFORTERM", 1.00);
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

double GulfMarineTariffRater::rateBrokerageByClass(const GulfMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_TARIFF.BROKERAGEBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineTariffRater::rateReserveForTerm(const GulfMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_TARIFF.RESERVEFORTERM", 1.10);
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

double GulfMarineTariffRater::rateDiscount(const GulfMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_TARIFF.DISCOUNT", 1.00);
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

}  // namespace qnm::pricing
