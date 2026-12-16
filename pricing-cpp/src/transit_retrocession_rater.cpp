// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitRetrocessionRater::TransitRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit retrocession");
    }
}

double TransitRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitRetrocessionRater::baseRate(const TransitRetrocessionInput& in) const {
    const double rate = lookup("TRANSIT_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> TransitRetrocessionRater::validate(const TransitRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double TransitRetrocessionRater::rateExcessByAge(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.EXCESSBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRetrocessionRater::rateBrokerageByAge(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.BROKERAGEBYAGE", 1.25);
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

double TransitRetrocessionRater::rateLoadingByAge(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.LOADINGBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRetrocessionRater::rateLevyByAge(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.LEVYBYAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRetrocessionRater::rateDiscountByClass(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.DISCOUNTBYCLASS", 1.00);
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

double TransitRetrocessionRater::rateReserveByRoute(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRetrocessionRater::rateSurchargeForTerm(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.SURCHARGEFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRetrocessionRater::rateLevyByRoute(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.LEVYBYROUTE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRetrocessionRater::rateExcessByRoute(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.EXCESSBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRetrocessionRater::rateCommissionByAge(const TransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RETROCESSION.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
