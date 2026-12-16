// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceCoverageRater::EmeaReinsuranceCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance coverage");
    }
}

double EmeaReinsuranceCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceCoverageRater::baseRate(const EmeaReinsuranceCoverageInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_COVERAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaReinsuranceCoverageRater::validate(const EmeaReinsuranceCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaReinsuranceCoverageRater::rateLevy(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.LEVY", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCoverageRater::rateLoadingByAge(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.LOADINGBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCoverageRater::rateReserveByAge(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.RESERVEBYAGE", 1.10);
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

double EmeaReinsuranceCoverageRater::rateCommissionByRoute(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.COMMISSIONBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCoverageRater::rateLoadingForPeril(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.LOADINGFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCoverageRater::rateDiscountByClass(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.DISCOUNTBYCLASS", 0.85);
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

double EmeaReinsuranceCoverageRater::rateSurchargeForTerm(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCoverageRater::rateSurcharge(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.SURCHARGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCoverageRater::rateLevyForPeril(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.LEVYFORPERIL", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCoverageRater::rateDiscountByRoute(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.DISCOUNTBYROUTE", 0.95);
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

double EmeaReinsuranceCoverageRater::rateExcessForTerm(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.EXCESSFORTERM", 1.10);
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

double EmeaReinsuranceCoverageRater::rateSurchargeByRoute(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.SURCHARGEBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceCoverageRater::rateReserveForTerm(const EmeaReinsuranceCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_COVERAGE.RESERVEFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
