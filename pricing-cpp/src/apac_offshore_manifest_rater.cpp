// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreManifestRater::ApacOffshoreManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore manifest");
    }
}

double ApacOffshoreManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreManifestRater::baseRate(const ApacOffshoreManifestInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacOffshoreManifestRater::validate(const ApacOffshoreManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacOffshoreManifestRater::rateExcessByClass(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.EXCESSBYCLASS", 1.00);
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

double ApacOffshoreManifestRater::rateSurchargeForTerm(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.SURCHARGEFORTERM", 1.00);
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

double ApacOffshoreManifestRater::rateReserveByRoute(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.RESERVEBYROUTE", 1.00);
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

double ApacOffshoreManifestRater::rateCommissionForPeril(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.COMMISSIONFORPERIL", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreManifestRater::rateCommissionByAge(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.COMMISSIONBYAGE", 1.10);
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

double ApacOffshoreManifestRater::rateReserve(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.RESERVE", 1.00);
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

double ApacOffshoreManifestRater::rateBrokerageForPeril(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.BROKERAGEFORPERIL", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreManifestRater::rateLoadingByClass(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.LOADINGBYCLASS", 1.00);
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

double ApacOffshoreManifestRater::rateSurchargeByAge(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.SURCHARGEBYAGE", 1.00);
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

double ApacOffshoreManifestRater::rateLevyByRoute(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.LEVYBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreManifestRater::rateDiscountForTerm(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.DISCOUNTFORTERM", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreManifestRater::rateLevyForTerm(const ApacOffshoreManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_MANIFEST.LEVYFORTERM", 1.10);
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

}  // namespace qnm::pricing
