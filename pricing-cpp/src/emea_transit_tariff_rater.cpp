// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitTariffRater::EmeaTransitTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit tariff");
    }
}

double EmeaTransitTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitTariffRater::baseRate(const EmeaTransitTariffInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaTransitTariffRater::validate(const EmeaTransitTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaTransitTariffRater::rateReserve(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.RESERVE", 0.85);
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

double EmeaTransitTariffRater::rateLevyForPeril(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.LEVYFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitTariffRater::rateCommission(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.COMMISSION", 1.25);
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

double EmeaTransitTariffRater::rateLevyForTerm(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.LEVYFORTERM", 1.00);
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

double EmeaTransitTariffRater::rateCommissionByRoute(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.COMMISSIONBYROUTE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitTariffRater::rateLoadingForPeril(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.LOADINGFORPERIL", 1.00);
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

double EmeaTransitTariffRater::rateLevyByRoute(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.LEVYBYROUTE", 0.85);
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

double EmeaTransitTariffRater::rateReserveByRoute(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.RESERVEBYROUTE", 1.00);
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

double EmeaTransitTariffRater::rateDiscountForPeril(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.DISCOUNTFORPERIL", 0.95);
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

double EmeaTransitTariffRater::rateDiscountByClass(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.DISCOUNTBYCLASS", 0.85);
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

double EmeaTransitTariffRater::rateReserveByAge(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.RESERVEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitTariffRater::rateSurchargeForTerm(const EmeaTransitTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_TARIFF.SURCHARGEFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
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
