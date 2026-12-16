// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitVoyageRater::TransitVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit voyage");
    }
}

double TransitVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitVoyageRater::baseRate(const TransitVoyageInput& in) const {
    const double rate = lookup("TRANSIT_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> TransitVoyageRater::validate(const TransitVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double TransitVoyageRater::rateLoadingByAge(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.LOADINGBYAGE", 0.85);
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

double TransitVoyageRater::rateBrokerageByRoute(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitVoyageRater::rateDiscount(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.DISCOUNT", 1.25);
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

double TransitVoyageRater::rateExcessForTerm(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.EXCESSFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitVoyageRater::rateSurcharge(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.SURCHARGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitVoyageRater::rateSurchargeByClass(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.SURCHARGEBYCLASS", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitVoyageRater::rateLevyByRoute(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.LEVYBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitVoyageRater::rateSurchargeForTerm(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.SURCHARGEFORTERM", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitVoyageRater::rateCommissionByClass(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.COMMISSIONBYCLASS", 1.25);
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

double TransitVoyageRater::rateReserveForTerm(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.RESERVEFORTERM", 1.25);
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

double TransitVoyageRater::rateDiscountByRoute(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.DISCOUNTBYROUTE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitVoyageRater::rateReserveByClass(const TransitVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_VOYAGE.RESERVEBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
