// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineTreatyRater::EmeaMarineTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine treaty");
    }
}

double EmeaMarineTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineTreatyRater::baseRate(const EmeaMarineTreatyInput& in) const {
    const double rate = lookup("EMEA_MARINE_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaMarineTreatyRater::validate(const EmeaMarineTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaMarineTreatyRater::rateExcessForPeril(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.EXCESSFORPERIL", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineTreatyRater::rateLevyByRoute(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.LEVYBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineTreatyRater::rateBrokerage(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.BROKERAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineTreatyRater::rateSurchargeByAge(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.SURCHARGEBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineTreatyRater::rateExcessForTerm(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.EXCESSFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineTreatyRater::rateExcess(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.EXCESS", 0.85);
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

double EmeaMarineTreatyRater::rateLoadingForPeril(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.LOADINGFORPERIL", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineTreatyRater::rateSurchargeByRoute(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.SURCHARGEBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineTreatyRater::rateSurchargeForTerm(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.SURCHARGEFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineTreatyRater::rateExcessByClass(const EmeaMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_TREATY.EXCESSBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
