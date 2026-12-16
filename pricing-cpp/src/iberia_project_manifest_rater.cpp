// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectManifestRater::IberiaProjectManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project manifest");
    }
}

double IberiaProjectManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectManifestRater::baseRate(const IberiaProjectManifestInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaProjectManifestRater::validate(const IberiaProjectManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double IberiaProjectManifestRater::rateExcessForTerm(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.EXCESSFORTERM", 1.00);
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

double IberiaProjectManifestRater::rateExcessForPeril(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.EXCESSFORPERIL", 0.95);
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

double IberiaProjectManifestRater::rateLoadingForPeril(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.LOADINGFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectManifestRater::rateBrokerage(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.BROKERAGE", 1.10);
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

double IberiaProjectManifestRater::rateReserve(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.RESERVE", 1.10);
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

double IberiaProjectManifestRater::rateReserveByClass(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.RESERVEBYCLASS", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectManifestRater::rateSurchargeForTerm(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.SURCHARGEFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectManifestRater::rateCommissionByClass(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.COMMISSIONBYCLASS", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectManifestRater::rateReserveByAge(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.RESERVEBYAGE", 0.85);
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

double IberiaProjectManifestRater::rateLevy(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.LEVY", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectManifestRater::rateLoadingByAge(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.LOADINGBYAGE", 0.95);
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

double IberiaProjectManifestRater::rateLoading(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.LOADING", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectManifestRater::rateBrokerageForTerm(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.BROKERAGEFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectManifestRater::rateLevyByRoute(const IberiaProjectManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_MANIFEST.LEVYBYROUTE", 0.85);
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

}  // namespace qnm::pricing
