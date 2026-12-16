// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreManifestRater::OffshoreManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore manifest");
    }
}

double OffshoreManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreManifestRater::baseRate(const OffshoreManifestInput& in) const {
    const double rate = lookup("OFFSHORE_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> OffshoreManifestRater::validate(const OffshoreManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double OffshoreManifestRater::rateSurchargeByRoute(const OffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_MANIFEST.SURCHARGEBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreManifestRater::rateLoadingForPeril(const OffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_MANIFEST.LOADINGFORPERIL", 0.95);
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

double OffshoreManifestRater::rateExcessByAge(const OffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_MANIFEST.EXCESSBYAGE", 1.00);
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

double OffshoreManifestRater::rateDiscountByClass(const OffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_MANIFEST.DISCOUNTBYCLASS", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreManifestRater::rateCommissionByAge(const OffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_MANIFEST.COMMISSIONBYAGE", 1.25);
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

double OffshoreManifestRater::rateLevy(const OffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_MANIFEST.LEVY", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreManifestRater::rateBrokerage(const OffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_MANIFEST.BROKERAGE", 1.10);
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

double OffshoreManifestRater::rateBrokerageForPeril(const OffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_MANIFEST.BROKERAGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreManifestRater::rateExcessForPeril(const OffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_MANIFEST.EXCESSFORPERIL", 1.00);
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

}  // namespace qnm::pricing
