// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceManifestRater::ReinsuranceManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance manifest");
    }
}

double ReinsuranceManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceManifestRater::baseRate(const ReinsuranceManifestInput& in) const {
    const double rate = lookup("REINSURANCE_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ReinsuranceManifestRater::validate(const ReinsuranceManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double ReinsuranceManifestRater::rateCommissionByAge(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.COMMISSIONBYAGE", 1.10);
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

double ReinsuranceManifestRater::rateCommissionByRoute(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.COMMISSIONBYROUTE", 1.10);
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

double ReinsuranceManifestRater::rateLoading(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.LOADING", 1.10);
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

double ReinsuranceManifestRater::rateLevyByClass(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.LEVYBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceManifestRater::rateExcess(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.EXCESS", 1.25);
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

double ReinsuranceManifestRater::rateDiscountByRoute(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.DISCOUNTBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceManifestRater::rateExcessByAge(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.EXCESSBYAGE", 1.25);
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

double ReinsuranceManifestRater::rateBrokerageForTerm(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.BROKERAGEFORTERM", 0.95);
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

double ReinsuranceManifestRater::rateCommissionByClass(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.COMMISSIONBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceManifestRater::rateBrokerageByClass(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.BROKERAGEBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceManifestRater::rateLoadingByAge(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.LOADINGBYAGE", 1.25);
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

double ReinsuranceManifestRater::rateLevyByRoute(const ReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_MANIFEST.LEVYBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
