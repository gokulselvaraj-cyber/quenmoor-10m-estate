// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoManifestRater::NordicCargoManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo manifest");
    }
}

double NordicCargoManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoManifestRater::baseRate(const NordicCargoManifestInput& in) const {
    const double rate = lookup("NORDIC_CARGO_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicCargoManifestRater::validate(const NordicCargoManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicCargoManifestRater::rateReserve(const NordicCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_MANIFEST.RESERVE", 0.85);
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

double NordicCargoManifestRater::rateLevyForTerm(const NordicCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_MANIFEST.LEVYFORTERM", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoManifestRater::rateDiscountForPeril(const NordicCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_MANIFEST.DISCOUNTFORPERIL", 0.85);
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

double NordicCargoManifestRater::rateBrokerageByClass(const NordicCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_MANIFEST.BROKERAGEBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoManifestRater::rateCommissionByRoute(const NordicCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_MANIFEST.COMMISSIONBYROUTE", 1.25);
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

double NordicCargoManifestRater::rateBrokerageByAge(const NordicCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_MANIFEST.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoManifestRater::rateExcessForTerm(const NordicCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_MANIFEST.EXCESSFORTERM", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoManifestRater::rateSurchargeByAge(const NordicCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_MANIFEST.SURCHARGEBYAGE", 1.00);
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

double NordicCargoManifestRater::rateCommissionByClass(const NordicCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_MANIFEST.COMMISSIONBYCLASS", 0.85);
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

}  // namespace qnm::pricing
