// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullInstalmentRater::EmeaHullInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull instalment");
    }
}

double EmeaHullInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullInstalmentRater::baseRate(const EmeaHullInstalmentInput& in) const {
    const double rate = lookup("EMEA_HULL_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaHullInstalmentRater::validate(const EmeaHullInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaHullInstalmentRater::rateExcessByClass(const EmeaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSTALMENT.EXCESSBYCLASS", 1.00);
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

double EmeaHullInstalmentRater::rateBrokerageByRoute(const EmeaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSTALMENT.BROKERAGEBYROUTE", 1.10);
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

double EmeaHullInstalmentRater::rateDiscountByClass(const EmeaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSTALMENT.DISCOUNTBYCLASS", 1.25);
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

double EmeaHullInstalmentRater::rateSurchargeForTerm(const EmeaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSTALMENT.SURCHARGEFORTERM", 0.95);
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

double EmeaHullInstalmentRater::rateBrokerageByClass(const EmeaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSTALMENT.BROKERAGEBYCLASS", 1.10);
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

double EmeaHullInstalmentRater::rateExcessByRoute(const EmeaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSTALMENT.EXCESSBYROUTE", 1.10);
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

double EmeaHullInstalmentRater::rateCommissionByRoute(const EmeaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSTALMENT.COMMISSIONBYROUTE", 1.10);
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

double EmeaHullInstalmentRater::rateSurchargeByClass(const EmeaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSTALMENT.SURCHARGEBYCLASS", 1.10);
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

double EmeaHullInstalmentRater::rateDiscountForPeril(const EmeaHullInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_INSTALMENT.DISCOUNTFORPERIL", 0.95);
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

}  // namespace qnm::pricing
