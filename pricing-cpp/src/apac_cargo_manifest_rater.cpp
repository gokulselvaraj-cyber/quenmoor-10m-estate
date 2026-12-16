// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoManifestRater::ApacCargoManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo manifest");
    }
}

double ApacCargoManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoManifestRater::baseRate(const ApacCargoManifestInput& in) const {
    const double rate = lookup("APAC_CARGO_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacCargoManifestRater::validate(const ApacCargoManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacCargoManifestRater::rateLoadingByAge(const ApacCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_MANIFEST.LOADINGBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoManifestRater::rateLoadingByClass(const ApacCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_MANIFEST.LOADINGBYCLASS", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoManifestRater::rateLoadingForTerm(const ApacCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_MANIFEST.LOADINGFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoManifestRater::rateLevyByClass(const ApacCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_MANIFEST.LEVYBYCLASS", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoManifestRater::rateSurchargeByClass(const ApacCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_MANIFEST.SURCHARGEBYCLASS", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoManifestRater::rateCommissionByRoute(const ApacCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_MANIFEST.COMMISSIONBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoManifestRater::rateReserveForPeril(const ApacCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_MANIFEST.RESERVEFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoManifestRater::rateCommissionByAge(const ApacCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_MANIFEST.COMMISSIONBYAGE", 1.25);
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

double ApacCargoManifestRater::rateDiscountForTerm(const ApacCargoManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_MANIFEST.DISCOUNTFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
