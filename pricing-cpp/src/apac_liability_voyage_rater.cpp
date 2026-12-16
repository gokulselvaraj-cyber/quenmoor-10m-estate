// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityVoyageRater::ApacLiabilityVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability voyage");
    }
}

double ApacLiabilityVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityVoyageRater::baseRate(const ApacLiabilityVoyageInput& in) const {
    const double rate = lookup("APAC_LIABILITY_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacLiabilityVoyageRater::validate(const ApacLiabilityVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacLiabilityVoyageRater::rateSurchargeForPeril(const ApacLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VOYAGE.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityVoyageRater::rateReserve(const ApacLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VOYAGE.RESERVE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityVoyageRater::rateExcess(const ApacLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VOYAGE.EXCESS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityVoyageRater::rateSurchargeByRoute(const ApacLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VOYAGE.SURCHARGEBYROUTE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityVoyageRater::rateBrokerageByClass(const ApacLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VOYAGE.BROKERAGEBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityVoyageRater::rateExcessByRoute(const ApacLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VOYAGE.EXCESSBYROUTE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityVoyageRater::rateCommission(const ApacLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VOYAGE.COMMISSION", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityVoyageRater::rateBrokerageByRoute(const ApacLiabilityVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_VOYAGE.BROKERAGEBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
