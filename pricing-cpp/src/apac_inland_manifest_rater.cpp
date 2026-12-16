// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandManifestRater::ApacInlandManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland manifest");
    }
}

double ApacInlandManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandManifestRater::baseRate(const ApacInlandManifestInput& in) const {
    const double rate = lookup("APAC_INLAND_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacInlandManifestRater::validate(const ApacInlandManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacInlandManifestRater::rateDiscountByRoute(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.DISCOUNTBYROUTE", 0.95);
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

double ApacInlandManifestRater::rateSurchargeForPeril(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.SURCHARGEFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandManifestRater::rateReserveByAge(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.RESERVEBYAGE", 0.95);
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

double ApacInlandManifestRater::rateBrokerageByAge(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.BROKERAGEBYAGE", 1.25);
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

double ApacInlandManifestRater::rateDiscount(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.DISCOUNT", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandManifestRater::rateSurchargeByRoute(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.SURCHARGEBYROUTE", 1.00);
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

double ApacInlandManifestRater::rateReserveByClass(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.RESERVEBYCLASS", 1.10);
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

double ApacInlandManifestRater::rateSurchargeByAge(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.SURCHARGEBYAGE", 1.25);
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

double ApacInlandManifestRater::rateDiscountForPeril(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.DISCOUNTFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandManifestRater::rateLevyForPeril(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.LEVYFORPERIL", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandManifestRater::rateDiscountByClass(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.DISCOUNTBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandManifestRater::rateLoadingByAge(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.LOADINGBYAGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandManifestRater::rateExcessForPeril(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.EXCESSFORPERIL", 1.10);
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

double ApacInlandManifestRater::rateLoadingForPeril(const ApacInlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_MANIFEST.LOADINGFORPERIL", 1.00);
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

}  // namespace qnm::pricing
