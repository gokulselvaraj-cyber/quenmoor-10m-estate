// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_fleet_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerFleetManifestRater::AmerFleetManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer fleet manifest");
    }
}

double AmerFleetManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerFleetManifestRater::baseRate(const AmerFleetManifestInput& in) const {
    const double rate = lookup("AMER_FLEET_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerFleetManifestRater::validate(const AmerFleetManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerFleetManifestRater::rateDiscountByRoute(const AmerFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_MANIFEST.DISCOUNTBYROUTE", 0.95);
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

double AmerFleetManifestRater::rateReserveForPeril(const AmerFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_MANIFEST.RESERVEFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetManifestRater::rateBrokerage(const AmerFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_MANIFEST.BROKERAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetManifestRater::rateLoadingForTerm(const AmerFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_MANIFEST.LOADINGFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetManifestRater::rateDiscountForTerm(const AmerFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_MANIFEST.DISCOUNTFORTERM", 1.25);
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

double AmerFleetManifestRater::rateCommissionByAge(const AmerFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_MANIFEST.COMMISSIONBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetManifestRater::rateBrokerageByClass(const AmerFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_MANIFEST.BROKERAGEBYCLASS", 0.85);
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

double AmerFleetManifestRater::rateBrokerageByAge(const AmerFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_MANIFEST.BROKERAGEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerFleetManifestRater::rateReserveByClass(const AmerFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_FLEET_MANIFEST.RESERVEBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
