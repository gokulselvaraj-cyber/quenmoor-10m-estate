// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_cargo_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfCargoManifestRater::GulfCargoManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf cargo manifest");
    }
}

double GulfCargoManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfCargoManifestRater::baseRate(const GulfCargoManifestInput& in) const {
    const double rate = lookup("GULF_CARGO_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfCargoManifestRater::validate(const GulfCargoManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfCargoManifestRater::rateBrokerageForPeril(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.BROKERAGEFORPERIL", 1.25);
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

double GulfCargoManifestRater::rateExcessByAge(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.EXCESSBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoManifestRater::rateLoadingForTerm(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.LOADINGFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoManifestRater::rateReserveForTerm(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.RESERVEFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoManifestRater::rateDiscountByRoute(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.DISCOUNTBYROUTE", 1.00);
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

double GulfCargoManifestRater::rateLoadingByAge(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.LOADINGBYAGE", 1.25);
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

double GulfCargoManifestRater::rateSurchargeByAge(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.SURCHARGEBYAGE", 0.95);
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

double GulfCargoManifestRater::rateLevyByAge(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.LEVYBYAGE", 1.10);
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

double GulfCargoManifestRater::rateSurcharge(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.SURCHARGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfCargoManifestRater::rateLoadingByClass(const GulfCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_CARGO_MANIFEST.LOADINGBYCLASS", 0.85);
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

}  // namespace qnm::pricing
