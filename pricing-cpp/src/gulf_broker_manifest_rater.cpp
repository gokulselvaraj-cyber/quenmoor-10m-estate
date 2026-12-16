// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerManifestRater::GulfBrokerManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker manifest");
    }
}

double GulfBrokerManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerManifestRater::baseRate(const GulfBrokerManifestInput& in) const {
    const double rate = lookup("GULF_BROKER_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfBrokerManifestRater::validate(const GulfBrokerManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double GulfBrokerManifestRater::rateCommissionForTerm(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.COMMISSIONFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerManifestRater::rateLevyForPeril(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.LEVYFORPERIL", 1.10);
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

double GulfBrokerManifestRater::rateSurcharge(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.SURCHARGE", 0.85);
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

double GulfBrokerManifestRater::rateBrokerageByRoute(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.BROKERAGEBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerManifestRater::rateLoadingForPeril(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.LOADINGFORPERIL", 1.10);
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

double GulfBrokerManifestRater::rateLoading(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.LOADING", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerManifestRater::rateCommissionForPeril(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.COMMISSIONFORPERIL", 1.25);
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

double GulfBrokerManifestRater::rateBrokerageByClass(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.BROKERAGEBYCLASS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerManifestRater::rateDiscountForPeril(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.DISCOUNTFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerManifestRater::rateBrokerageByAge(const GulfBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_MANIFEST.BROKERAGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
