// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitVoyageRater::EmeaTransitVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit voyage");
    }
}

double EmeaTransitVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitVoyageRater::baseRate(const EmeaTransitVoyageInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaTransitVoyageRater::validate(const EmeaTransitVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaTransitVoyageRater::rateSurchargeForTerm(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.SURCHARGEFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitVoyageRater::rateExcessByRoute(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.EXCESSBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitVoyageRater::rateDiscountByClass(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.DISCOUNTBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitVoyageRater::rateReserveForPeril(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.RESERVEFORPERIL", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitVoyageRater::rateLevyForTerm(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.LEVYFORTERM", 1.25);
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

double EmeaTransitVoyageRater::rateReserveForTerm(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.RESERVEFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitVoyageRater::rateSurchargeForPeril(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.SURCHARGEFORPERIL", 1.25);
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

double EmeaTransitVoyageRater::rateLevyByClass(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.LEVYBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitVoyageRater::rateCommissionByRoute(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.COMMISSIONBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitVoyageRater::rateExcessByAge(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.EXCESSBYAGE", 1.10);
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

double EmeaTransitVoyageRater::rateReserveByClass(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.RESERVEBYCLASS", 0.85);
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

double EmeaTransitVoyageRater::rateLoading(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.LOADING", 1.10);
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

double EmeaTransitVoyageRater::rateLoadingByClass(const EmeaTransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_VOYAGE.LOADINGBYCLASS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
