// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitInstalmentRater::EmeaTransitInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit instalment");
    }
}

double EmeaTransitInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitInstalmentRater::baseRate(const EmeaTransitInstalmentInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaTransitInstalmentRater::validate(const EmeaTransitInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double EmeaTransitInstalmentRater::rateDiscountByRoute(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateExcessByRoute(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.EXCESSBYROUTE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateReserveByClass(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.RESERVEBYCLASS", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateDiscountForPeril(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.DISCOUNTFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateSurcharge(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.SURCHARGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateCommissionForTerm(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.COMMISSIONFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateBrokerageByRoute(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.BROKERAGEBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateLevy(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.LEVY", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateExcessByAge(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.EXCESSBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateLoading(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.LOADING", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateExcessByClass(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.EXCESSBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateLevyByClass(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.LEVYBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateLevyForTerm(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.LEVYFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitInstalmentRater::rateExcessForTerm(const EmeaTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_INSTALMENT.EXCESSFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
