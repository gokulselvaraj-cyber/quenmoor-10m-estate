// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_hull_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaHullSettlementRater::EmeaHullSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea hull settlement");
    }
}

double EmeaHullSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaHullSettlementRater::baseRate(const EmeaHullSettlementInput& in) const {
    const double rate = lookup("EMEA_HULL_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaHullSettlementRater::validate(const EmeaHullSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaHullSettlementRater::rateLoadingForTerm(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.LOADINGFORTERM", 0.85);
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

double EmeaHullSettlementRater::rateReserveByRoute(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.RESERVEBYROUTE", 0.85);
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

double EmeaHullSettlementRater::rateCommissionByClass(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.COMMISSIONBYCLASS", 1.00);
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

double EmeaHullSettlementRater::rateLevy(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.LEVY", 0.85);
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

double EmeaHullSettlementRater::rateBrokerage(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.BROKERAGE", 1.10);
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

double EmeaHullSettlementRater::rateDiscountByAge(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.DISCOUNTBYAGE", 0.95);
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

double EmeaHullSettlementRater::rateDiscountForTerm(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.DISCOUNTFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSettlementRater::rateBrokerageByAge(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.BROKERAGEBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaHullSettlementRater::rateSurchargeForTerm(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.SURCHARGEFORTERM", 0.85);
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

double EmeaHullSettlementRater::rateSurchargeForPeril(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.SURCHARGEFORPERIL", 1.25);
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

double EmeaHullSettlementRater::rateExcess(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.EXCESS", 1.00);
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

double EmeaHullSettlementRater::rateExcessByRoute(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.EXCESSBYROUTE", 1.10);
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

double EmeaHullSettlementRater::rateCommissionByRoute(const EmeaHullSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_HULL_SETTLEMENT.COMMISSIONBYROUTE", 1.25);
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

}  // namespace qnm::pricing
