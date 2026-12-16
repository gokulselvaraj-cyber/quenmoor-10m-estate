// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_manifest_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceManifestRater::EmeaReinsuranceManifestRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance manifest");
    }
}

double EmeaReinsuranceManifestRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceManifestRater::baseRate(const EmeaReinsuranceManifestInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_MANIFEST.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceManifestRater::validate(const EmeaReinsuranceManifestInput& in) const {
    std::vector<std::string> problems;
    if (in.manifest_no.empty()) problems.emplace_back("manifest no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaReinsuranceManifestRater::rateCommissionByClass(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.COMMISSIONBYCLASS", 1.10);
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

double EmeaReinsuranceManifestRater::rateLevyForPeril(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.LEVYFORPERIL", 1.10);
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

double EmeaReinsuranceManifestRater::rateReserveForPeril(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.RESERVEFORPERIL", 0.85);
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

double EmeaReinsuranceManifestRater::rateLevyForTerm(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.LEVYFORTERM", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceManifestRater::rateCommissionForTerm(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.COMMISSIONFORTERM", 1.00);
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

double EmeaReinsuranceManifestRater::rateCommissionByRoute(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.COMMISSIONBYROUTE", 0.85);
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

double EmeaReinsuranceManifestRater::rateLevy(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.LEVY", 0.95);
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

double EmeaReinsuranceManifestRater::rateReserveForTerm(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.RESERVEFORTERM", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceManifestRater::rateDiscountForTerm(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.DISCOUNTFORTERM", 1.00);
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

double EmeaReinsuranceManifestRater::rateExcessForPeril(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.EXCESSFORPERIL", 0.85);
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

double EmeaReinsuranceManifestRater::rateExcessByRoute(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.EXCESSBYROUTE", 1.10);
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

double EmeaReinsuranceManifestRater::rateSurchargeByAge(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.SURCHARGEBYAGE", 0.95);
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

double EmeaReinsuranceManifestRater::rateExcessByClass(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.EXCESSBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceManifestRater::rateBrokerageByClass(const EmeaReinsuranceManifestInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_MANIFEST.BROKERAGEBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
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
