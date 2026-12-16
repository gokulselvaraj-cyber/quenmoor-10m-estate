// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_reinsurance_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaReinsuranceManifestRater::IberiaReinsuranceManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia reinsurance manifest");
    }
}

double IberiaReinsuranceManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaReinsuranceManifestRater::baseRate(const IberiaReinsuranceManifestInput& in) const {
    const double rate = lookup("IBERIA_REINSURANCE_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaReinsuranceManifestRater::validate(const IberiaReinsuranceManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaReinsuranceManifestRater::rateExcessForTerm(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.EXCESSFORTERM", 0.85);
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

double IberiaReinsuranceManifestRater::rateDiscountByRoute(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.DISCOUNTBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceManifestRater::rateReserveForPeril(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.RESERVEFORPERIL", 1.10);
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

double IberiaReinsuranceManifestRater::rateDiscountByAge(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.DISCOUNTBYAGE", 1.10);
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

double IberiaReinsuranceManifestRater::rateReserveForTerm(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.RESERVEFORTERM", 0.85);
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

double IberiaReinsuranceManifestRater::rateLevyByAge(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.LEVYBYAGE", 0.85);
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

double IberiaReinsuranceManifestRater::rateDiscountForTerm(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.DISCOUNTFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceManifestRater::rateBrokerageForPeril(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.BROKERAGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceManifestRater::rateLevyByClass(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.LEVYBYCLASS", 1.00);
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

double IberiaReinsuranceManifestRater::rateExcess(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.EXCESS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceManifestRater::rateLoadingByRoute(const IberiaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_MANIFEST.LOADINGBYROUTE", 1.25);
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

}  // namespace qnm::pricing
