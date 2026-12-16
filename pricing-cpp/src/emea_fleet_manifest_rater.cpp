// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetManifestRater::EmeaFleetManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet manifest");
    }
}

double EmeaFleetManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetManifestRater::baseRate(const EmeaFleetManifestInput& in) const {
    const double rate = lookup("EMEA_FLEET_MANIFEST.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaFleetManifestRater::validate(const EmeaFleetManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaFleetManifestRater::rateLevyByClass(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.LEVYBYCLASS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetManifestRater::rateBrokerage(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.BROKERAGE", 1.25);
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

double EmeaFleetManifestRater::rateBrokerageForTerm(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.BROKERAGEFORTERM", 1.10);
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

double EmeaFleetManifestRater::rateReserveForTerm(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.RESERVEFORTERM", 1.25);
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

double EmeaFleetManifestRater::rateSurchargeForPeril(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.SURCHARGEFORPERIL", 1.25);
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

double EmeaFleetManifestRater::rateExcessForPeril(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.EXCESSFORPERIL", 1.00);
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

double EmeaFleetManifestRater::rateLoadingByAge(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.LOADINGBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetManifestRater::rateExcess(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.EXCESS", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetManifestRater::rateLoadingByClass(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.LOADINGBYCLASS", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetManifestRater::rateBrokerageByRoute(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.BROKERAGEBYROUTE", 1.00);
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

double EmeaFleetManifestRater::rateExcessForTerm(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.EXCESSFORTERM", 1.00);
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

double EmeaFleetManifestRater::rateDiscountForPeril(const EmeaFleetManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_MANIFEST.DISCOUNTFORPERIL", 0.95);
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

}  // namespace qnm::pricing
