// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_project_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerProjectManifestRater::AmerProjectManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer project manifest");
    }
}

double AmerProjectManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerProjectManifestRater::baseRate(const AmerProjectManifestInput& in) const {
    const double rate = lookup("AMER_PROJECT_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerProjectManifestRater::validate(const AmerProjectManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerProjectManifestRater::rateCommissionByClass(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.COMMISSIONBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectManifestRater::rateCommissionByAge(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.COMMISSIONBYAGE", 0.85);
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

double AmerProjectManifestRater::rateLevyForPeril(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.LEVYFORPERIL", 1.25);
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

double AmerProjectManifestRater::rateDiscountByAge(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.DISCOUNTBYAGE", 1.00);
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

double AmerProjectManifestRater::rateLevy(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.LEVY", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectManifestRater::rateBrokerageForTerm(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.BROKERAGEFORTERM", 0.85);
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

double AmerProjectManifestRater::rateReserveByRoute(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.RESERVEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectManifestRater::rateBrokerageByClass(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.BROKERAGEBYCLASS", 1.25);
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

double AmerProjectManifestRater::rateLevyForTerm(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.LEVYFORTERM", 1.10);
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

double AmerProjectManifestRater::rateLevyByAge(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.LEVYBYAGE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerProjectManifestRater::rateDiscountByClass(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.DISCOUNTBYCLASS", 1.00);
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

double AmerProjectManifestRater::rateReserveByAge(const AmerProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_PROJECT_MANIFEST.RESERVEBYAGE", 0.85);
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

}  // namespace qnm::pricing
