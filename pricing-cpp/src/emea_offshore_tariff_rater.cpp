// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreTariffRater::EmeaOffshoreTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore tariff");
    }
}

double EmeaOffshoreTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreTariffRater::baseRate(const EmeaOffshoreTariffInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaOffshoreTariffRater::validate(const EmeaOffshoreTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double EmeaOffshoreTariffRater::rateSurchargeByRoute(const EmeaOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TARIFF.SURCHARGEBYROUTE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreTariffRater::rateExcessForPeril(const EmeaOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TARIFF.EXCESSFORPERIL", 0.85);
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

double EmeaOffshoreTariffRater::rateDiscountForTerm(const EmeaOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TARIFF.DISCOUNTFORTERM", 0.85);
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

double EmeaOffshoreTariffRater::rateCommissionForTerm(const EmeaOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TARIFF.COMMISSIONFORTERM", 1.00);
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

double EmeaOffshoreTariffRater::rateLevyByClass(const EmeaOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TARIFF.LEVYBYCLASS", 0.85);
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

double EmeaOffshoreTariffRater::rateExcessByRoute(const EmeaOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TARIFF.EXCESSBYROUTE", 1.10);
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

double EmeaOffshoreTariffRater::rateBrokerageForPeril(const EmeaOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TARIFF.BROKERAGEFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreTariffRater::rateReserveForPeril(const EmeaOffshoreTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_TARIFF.RESERVEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
