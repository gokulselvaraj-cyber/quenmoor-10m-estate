// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoManifestRater::AmerCargoManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo manifest");
    }
}

double AmerCargoManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoManifestRater::baseRate(const AmerCargoManifestInput& in) const {
    const double rate = lookup("AMER_CARGO_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerCargoManifestRater::validate(const AmerCargoManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerCargoManifestRater::rateDiscountForPeril(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.DISCOUNTFORPERIL", 1.25);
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

double AmerCargoManifestRater::rateReserveForPeril(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.RESERVEFORPERIL", 1.25);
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

double AmerCargoManifestRater::rateReserveByClass(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.RESERVEBYCLASS", 1.00);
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

double AmerCargoManifestRater::rateBrokerageByRoute(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.BROKERAGEBYROUTE", 0.95);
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

double AmerCargoManifestRater::rateBrokerageForTerm(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoManifestRater::rateReserve(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.RESERVE", 1.00);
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

double AmerCargoManifestRater::rateReserveByAge(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.RESERVEBYAGE", 0.85);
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

double AmerCargoManifestRater::rateDiscountByAge(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.DISCOUNTBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoManifestRater::rateLoadingByClass(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.LOADINGBYCLASS", 1.25);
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

double AmerCargoManifestRater::rateSurchargeForPeril(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.SURCHARGEFORPERIL", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoManifestRater::rateReserveForTerm(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.RESERVEFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoManifestRater::rateLevyByAge(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.LEVYBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoManifestRater::rateCommission(const AmerCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_MANIFEST.COMMISSION", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
