// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceTreatyRater::EmeaReinsuranceTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance treaty");
    }
}

double EmeaReinsuranceTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceTreatyRater::baseRate(const EmeaReinsuranceTreatyInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaReinsuranceTreatyRater::validate(const EmeaReinsuranceTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaReinsuranceTreatyRater::rateExcessByRoute(const EmeaReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TREATY.EXCESSBYROUTE", 1.25);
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

double EmeaReinsuranceTreatyRater::rateBrokerage(const EmeaReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TREATY.BROKERAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceTreatyRater::rateLevyByRoute(const EmeaReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TREATY.LEVYBYROUTE", 1.25);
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

double EmeaReinsuranceTreatyRater::rateExcessForTerm(const EmeaReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TREATY.EXCESSFORTERM", 1.10);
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

double EmeaReinsuranceTreatyRater::rateCommissionByClass(const EmeaReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TREATY.COMMISSIONBYCLASS", 1.25);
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

double EmeaReinsuranceTreatyRater::rateDiscount(const EmeaReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TREATY.DISCOUNT", 1.00);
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

double EmeaReinsuranceTreatyRater::rateCommissionByRoute(const EmeaReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_TREATY.COMMISSIONBYROUTE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
