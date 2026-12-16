// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineInstalmentRater::EmeaMarineInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine instalment");
    }
}

double EmeaMarineInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineInstalmentRater::baseRate(const EmeaMarineInstalmentInput& in) const {
    const double rate = lookup("EMEA_MARINE_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaMarineInstalmentRater::validate(const EmeaMarineInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaMarineInstalmentRater::rateSurchargeByClass(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.SURCHARGEBYCLASS", 0.95);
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

double EmeaMarineInstalmentRater::rateBrokerage(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.BROKERAGE", 0.95);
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

double EmeaMarineInstalmentRater::rateLevyByAge(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.LEVYBYAGE", 1.10);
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

double EmeaMarineInstalmentRater::rateExcessForTerm(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.EXCESSFORTERM", 0.85);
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

double EmeaMarineInstalmentRater::rateBrokerageByAge(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.BROKERAGEBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInstalmentRater::rateLevy(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.LEVY", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineInstalmentRater::rateCommissionByClass(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.COMMISSIONBYCLASS", 0.85);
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

double EmeaMarineInstalmentRater::rateCommissionByRoute(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.COMMISSIONBYROUTE", 1.25);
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

double EmeaMarineInstalmentRater::rateLoadingForTerm(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.LOADINGFORTERM", 0.95);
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

double EmeaMarineInstalmentRater::rateLevyForTerm(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.LEVYFORTERM", 1.25);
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

double EmeaMarineInstalmentRater::rateLevyByRoute(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.LEVYBYROUTE", 1.00);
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

double EmeaMarineInstalmentRater::rateDiscountByClass(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.DISCOUNTBYCLASS", 0.85);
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

double EmeaMarineInstalmentRater::rateSurchargeByRoute(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.SURCHARGEBYROUTE", 0.85);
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

double EmeaMarineInstalmentRater::rateReserveForTerm(const EmeaMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_INSTALMENT.RESERVEFORTERM", 1.25);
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
