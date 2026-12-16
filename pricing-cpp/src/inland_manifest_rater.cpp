// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandManifestRater::InlandManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland manifest");
    }
}

double InlandManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandManifestRater::baseRate(const InlandManifestInput& in) const {
    const double rate = lookup("INLAND_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> InlandManifestRater::validate(const InlandManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double InlandManifestRater::rateReserveForPeril(const InlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_MANIFEST.RESERVEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandManifestRater::rateExcessByClass(const InlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_MANIFEST.EXCESSBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandManifestRater::rateDiscount(const InlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_MANIFEST.DISCOUNT", 0.85);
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

double InlandManifestRater::rateCommissionByClass(const InlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_MANIFEST.COMMISSIONBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandManifestRater::rateReserveByAge(const InlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_MANIFEST.RESERVEBYAGE", 1.00);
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

double InlandManifestRater::rateReserveByRoute(const InlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_MANIFEST.RESERVEBYROUTE", 0.85);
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

double InlandManifestRater::rateSurchargeByRoute(const InlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_MANIFEST.SURCHARGEBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandManifestRater::rateBrokerageForTerm(const InlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_MANIFEST.BROKERAGEFORTERM", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandManifestRater::rateReserve(const InlandManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_MANIFEST.RESERVE", 0.85);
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

}  // namespace qnm::pricing
