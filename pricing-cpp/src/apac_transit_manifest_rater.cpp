// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitManifestRater::ApacTransitManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit manifest");
    }
}

double ApacTransitManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitManifestRater::baseRate(const ApacTransitManifestInput& in) const {
    const double rate = lookup("APAC_TRANSIT_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacTransitManifestRater::validate(const ApacTransitManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacTransitManifestRater::rateLevyByClass(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.LEVYBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitManifestRater::rateLoading(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.LOADING", 0.85);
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

double ApacTransitManifestRater::rateDiscountByAge(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.DISCOUNTBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitManifestRater::rateBrokerageByRoute(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.BROKERAGEBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitManifestRater::rateCommissionForPeril(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitManifestRater::rateSurcharge(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.SURCHARGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitManifestRater::rateLevyByAge(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.LEVYBYAGE", 1.25);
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

double ApacTransitManifestRater::rateSurchargeByRoute(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.SURCHARGEBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitManifestRater::rateDiscountByClass(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.DISCOUNTBYCLASS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitManifestRater::rateReserveByClass(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.RESERVEBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitManifestRater::rateBrokerage(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.BROKERAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitManifestRater::rateBrokerageByClass(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.BROKERAGEBYCLASS", 1.25);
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

double ApacTransitManifestRater::rateDiscountForPeril(const ApacTransitManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_MANIFEST.DISCOUNTFORPERIL", 0.95);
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

}  // namespace qnm::pricing
