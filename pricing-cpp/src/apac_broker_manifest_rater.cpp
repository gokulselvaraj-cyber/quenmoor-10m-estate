// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerManifestRater::ApacBrokerManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker manifest");
    }
}

double ApacBrokerManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerManifestRater::baseRate(const ApacBrokerManifestInput& in) const {
    const double rate = lookup("APAC_BROKER_MANIFEST.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacBrokerManifestRater::validate(const ApacBrokerManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacBrokerManifestRater::rateReserveForPeril(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerManifestRater::rateCommissionByRoute(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.COMMISSIONBYROUTE", 0.95);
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

double ApacBrokerManifestRater::rateDiscountByRoute(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.DISCOUNTBYROUTE", 0.95);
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

double ApacBrokerManifestRater::rateSurchargeByClass(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.SURCHARGEBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerManifestRater::rateCommissionByClass(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.COMMISSIONBYCLASS", 0.85);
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

double ApacBrokerManifestRater::rateExcess(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.EXCESS", 0.85);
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

double ApacBrokerManifestRater::rateReserveByAge(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.RESERVEBYAGE", 1.00);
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

double ApacBrokerManifestRater::rateLoadingForTerm(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.LOADINGFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerManifestRater::rateExcessForTerm(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.EXCESSFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerManifestRater::rateLoading(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.LOADING", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerManifestRater::rateReserveByRoute(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.RESERVEBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerManifestRater::rateLoadingByRoute(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.LOADINGBYROUTE", 1.10);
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

double ApacBrokerManifestRater::rateReserve(const ApacBrokerManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_MANIFEST.RESERVE", 0.85);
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

}  // namespace qnm::pricing
