// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullManifestRater::HullManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull manifest");
    }
}

double HullManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullManifestRater::baseRate(const HullManifestInput& in) const {
    const double rate = lookup("HULL_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> HullManifestRater::validate(const HullManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double HullManifestRater::rateDiscountByAge(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.DISCOUNTBYAGE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullManifestRater::rateExcess(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.EXCESS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullManifestRater::rateCommissionByClass(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.COMMISSIONBYCLASS", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullManifestRater::rateLevyByClass(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.LEVYBYCLASS", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullManifestRater::rateDiscountByRoute(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.DISCOUNTBYROUTE", 0.95);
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

double HullManifestRater::rateCommissionForTerm(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.COMMISSIONFORTERM", 1.10);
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

double HullManifestRater::rateExcessByAge(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.EXCESSBYAGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullManifestRater::rateExcessForPeril(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.EXCESSFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullManifestRater::rateSurchargeForPeril(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.SURCHARGEFORPERIL", 1.10);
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

double HullManifestRater::rateCommission(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.COMMISSION", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullManifestRater::rateBrokerageForTerm(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.BROKERAGEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullManifestRater::rateBrokerageByClass(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.BROKERAGEBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullManifestRater::rateCommissionByRoute(const HullManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_MANIFEST.COMMISSIONBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
