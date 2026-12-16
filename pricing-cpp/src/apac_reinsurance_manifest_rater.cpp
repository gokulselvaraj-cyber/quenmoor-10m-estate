// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceManifestRater::ApacReinsuranceManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance manifest");
    }
}

double ApacReinsuranceManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceManifestRater::baseRate(const ApacReinsuranceManifestInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceManifestRater::validate(const ApacReinsuranceManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacReinsuranceManifestRater::rateCommissionByRoute(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.COMMISSIONBYROUTE", 1.00);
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

double ApacReinsuranceManifestRater::rateLevyForTerm(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.LEVYFORTERM", 1.00);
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

double ApacReinsuranceManifestRater::rateSurchargeByAge(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.SURCHARGEBYAGE", 1.25);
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

double ApacReinsuranceManifestRater::rateReserve(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.RESERVE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceManifestRater::rateLoadingByRoute(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.LOADINGBYROUTE", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceManifestRater::rateExcess(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.EXCESS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceManifestRater::rateLoadingForTerm(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.LOADINGFORTERM", 1.10);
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

double ApacReinsuranceManifestRater::rateLoadingForPeril(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.LOADINGFORPERIL", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceManifestRater::rateReserveByAge(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.RESERVEBYAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceManifestRater::rateLoadingByClass(const ApacReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_MANIFEST.LOADINGBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
