// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreManifestRater::AmerOffshoreManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore manifest");
    }
}

double AmerOffshoreManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreManifestRater::baseRate(const AmerOffshoreManifestInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_MANIFEST.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerOffshoreManifestRater::validate(const AmerOffshoreManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerOffshoreManifestRater::rateLoadingByClass(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.LOADINGBYCLASS", 1.10);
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

double AmerOffshoreManifestRater::rateBrokerageByClass(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.BROKERAGEBYCLASS", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreManifestRater::rateDiscountForPeril(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.DISCOUNTFORPERIL", 1.25);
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

double AmerOffshoreManifestRater::rateCommissionByRoute(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.COMMISSIONBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreManifestRater::rateReserveForPeril(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.RESERVEFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreManifestRater::rateCommissionForTerm(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.COMMISSIONFORTERM", 1.00);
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

double AmerOffshoreManifestRater::rateSurchargeForTerm(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.SURCHARGEFORTERM", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreManifestRater::rateLevyForTerm(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.LEVYFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreManifestRater::rateLevyByClass(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.LEVYBYCLASS", 1.10);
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

double AmerOffshoreManifestRater::rateCommission(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.COMMISSION", 0.85);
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

double AmerOffshoreManifestRater::rateLevyForPeril(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.LEVYFORPERIL", 0.95);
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

double AmerOffshoreManifestRater::rateDiscount(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.DISCOUNT", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreManifestRater::rateExcessByClass(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.EXCESSBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreManifestRater::rateSurchargeByRoute(const AmerOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_MANIFEST.SURCHARGEBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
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
