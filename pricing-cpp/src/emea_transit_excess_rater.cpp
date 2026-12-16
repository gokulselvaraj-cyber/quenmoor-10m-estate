// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitExcessRater::EmeaTransitExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit excess");
    }
}

double EmeaTransitExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitExcessRater::baseRate(const EmeaTransitExcessInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitExcessRater::validate(const EmeaTransitExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaTransitExcessRater::rateExcessForTerm(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.EXCESSFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExcessRater::rateSurcharge(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.SURCHARGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExcessRater::rateBrokerageByClass(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.BROKERAGEBYCLASS", 1.25);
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

double EmeaTransitExcessRater::rateExcessByClass(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.EXCESSBYCLASS", 1.25);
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

double EmeaTransitExcessRater::rateLoadingForPeril(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.LOADINGFORPERIL", 1.00);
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

double EmeaTransitExcessRater::rateSurchargeByClass(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.SURCHARGEBYCLASS", 1.00);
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

double EmeaTransitExcessRater::rateCommissionForTerm(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.COMMISSIONFORTERM", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExcessRater::rateDiscount(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.DISCOUNT", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExcessRater::rateSurchargeByAge(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.SURCHARGEBYAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExcessRater::rateCommission(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.COMMISSION", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitExcessRater::rateLoadingByAge(const EmeaTransitExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_EXCESS.LOADINGBYAGE", 1.00);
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

}  // namespace qnm::pricing
