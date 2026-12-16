// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetManifestRater::ApacFleetManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet manifest");
    }
}

double ApacFleetManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetManifestRater::baseRate(const ApacFleetManifestInput& in) const {
    const double rate = lookup("APAC_FLEET_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacFleetManifestRater::validate(const ApacFleetManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacFleetManifestRater::rateCommissionByRoute(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.COMMISSIONBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetManifestRater::rateBrokerageByClass(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.BROKERAGEBYCLASS", 0.85);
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

double ApacFleetManifestRater::rateLoadingForPeril(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.LOADINGFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetManifestRater::rateBrokerageByRoute(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.BROKERAGEBYROUTE", 0.85);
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

double ApacFleetManifestRater::rateBrokerage(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.BROKERAGE", 1.00);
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

double ApacFleetManifestRater::rateLevyForTerm(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.LEVYFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetManifestRater::rateCommissionByClass(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.COMMISSIONBYCLASS", 0.85);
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

double ApacFleetManifestRater::rateReserve(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.RESERVE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetManifestRater::rateReserveByClass(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.RESERVEBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetManifestRater::rateExcessByRoute(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.EXCESSBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetManifestRater::rateDiscountForTerm(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.DISCOUNTFORTERM", 1.00);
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

double ApacFleetManifestRater::rateExcessForPeril(const ApacFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_MANIFEST.EXCESSFORPERIL", 1.10);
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

}  // namespace qnm::pricing
