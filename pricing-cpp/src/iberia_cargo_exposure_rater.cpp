// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoExposureRater::IberiaCargoExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo exposure");
    }
}

double IberiaCargoExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoExposureRater::baseRate(const IberiaCargoExposureInput& in) const {
    const double rate = lookup("IBERIA_CARGO_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaCargoExposureRater::validate(const IberiaCargoExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double IberiaCargoExposureRater::rateExcessForTerm(const IberiaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXPOSURE.EXCESSFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoExposureRater::rateDiscountByAge(const IberiaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXPOSURE.DISCOUNTBYAGE", 1.00);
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

double IberiaCargoExposureRater::rateLevyByRoute(const IberiaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXPOSURE.LEVYBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoExposureRater::rateDiscountForTerm(const IberiaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXPOSURE.DISCOUNTFORTERM", 0.95);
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

double IberiaCargoExposureRater::rateCommissionForTerm(const IberiaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXPOSURE.COMMISSIONFORTERM", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoExposureRater::rateSurcharge(const IberiaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXPOSURE.SURCHARGE", 1.25);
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

double IberiaCargoExposureRater::rateReserveByClass(const IberiaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXPOSURE.RESERVEBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoExposureRater::rateLevyByClass(const IberiaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXPOSURE.LEVYBYCLASS", 1.25);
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

double IberiaCargoExposureRater::rateBrokerageByAge(const IberiaCargoExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_EXPOSURE.BROKERAGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
