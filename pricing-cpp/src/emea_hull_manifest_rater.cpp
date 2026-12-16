// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullManifestRater::EmeaHullManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull manifest");
    }
}

double EmeaHullManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullManifestRater::baseRate(const EmeaHullManifestInput& in) const {
    const double rate = lookup("EMEA_HULL_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaHullManifestRater::validate(const EmeaHullManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaHullManifestRater::rateExcessByRoute(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.EXCESSBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullManifestRater::rateBrokerageByAge(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.BROKERAGEBYAGE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullManifestRater::rateCommissionForPeril(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.COMMISSIONFORPERIL", 1.00);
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

double EmeaHullManifestRater::rateSurchargeForPeril(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.SURCHARGEFORPERIL", 0.85);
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

double EmeaHullManifestRater::rateExcess(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.EXCESS", 1.00);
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

double EmeaHullManifestRater::rateLoadingByAge(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.LOADINGBYAGE", 1.00);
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

double EmeaHullManifestRater::rateBrokerageByRoute(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.BROKERAGEBYROUTE", 1.25);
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

double EmeaHullManifestRater::rateDiscountByAge(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.DISCOUNTBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullManifestRater::rateLevy(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.LEVY", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullManifestRater::rateBrokerageByClass(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.BROKERAGEBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullManifestRater::rateSurcharge(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.SURCHARGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullManifestRater::rateBrokerageForPeril(const EmeaHullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_MANIFEST.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
