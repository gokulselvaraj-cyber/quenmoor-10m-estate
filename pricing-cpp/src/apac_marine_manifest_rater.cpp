// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineManifestRater::ApacMarineManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine manifest");
    }
}

double ApacMarineManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineManifestRater::baseRate(const ApacMarineManifestInput& in) const {
    const double rate = lookup("APAC_MARINE_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacMarineManifestRater::validate(const ApacMarineManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ApacMarineManifestRater::rateCommissionByAge(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.COMMISSIONBYAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineManifestRater::rateLoadingByClass(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.LOADINGBYCLASS", 1.10);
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

double ApacMarineManifestRater::rateLevyForTerm(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.LEVYFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineManifestRater::rateSurchargeForPeril(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.SURCHARGEFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineManifestRater::rateCommissionByClass(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.COMMISSIONBYCLASS", 0.95);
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

double ApacMarineManifestRater::rateReserveByAge(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.RESERVEBYAGE", 0.85);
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

double ApacMarineManifestRater::rateCommissionForTerm(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.COMMISSIONFORTERM", 1.10);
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

double ApacMarineManifestRater::rateCommissionByRoute(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.COMMISSIONBYROUTE", 1.25);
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

double ApacMarineManifestRater::rateBrokerageByAge(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.BROKERAGEBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineManifestRater::rateLoadingForPeril(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.LOADINGFORPERIL", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineManifestRater::rateLoading(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.LOADING", 0.85);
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

double ApacMarineManifestRater::rateDiscountByClass(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineManifestRater::rateExcessByAge(const ApacMarineManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_MANIFEST.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
