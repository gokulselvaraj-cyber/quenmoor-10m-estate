// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerRouteRater::ApacBrokerRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker route");
    }
}

double ApacBrokerRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerRouteRater::baseRate(const ApacBrokerRouteInput& in) const {
    const double rate = lookup("APAC_BROKER_ROUTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacBrokerRouteRater::validate(const ApacBrokerRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double ApacBrokerRouteRater::rateReserveForPeril(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.RESERVEFORPERIL", 0.85);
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

double ApacBrokerRouteRater::rateBrokerageByRoute(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRouteRater::rateExcessByClass(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.EXCESSBYCLASS", 1.25);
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

double ApacBrokerRouteRater::rateBrokerageByClass(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.BROKERAGEBYCLASS", 0.95);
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

double ApacBrokerRouteRater::rateBrokerageForPeril(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.BROKERAGEFORPERIL", 0.85);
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

double ApacBrokerRouteRater::rateSurchargeByClass(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.SURCHARGEBYCLASS", 0.85);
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

double ApacBrokerRouteRater::rateLevyForPeril(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.LEVYFORPERIL", 1.00);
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

double ApacBrokerRouteRater::rateLevy(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.LEVY", 0.95);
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

double ApacBrokerRouteRater::rateCommissionForTerm(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.COMMISSIONFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRouteRater::rateDiscount(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.DISCOUNT", 1.25);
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

double ApacBrokerRouteRater::rateExcessByRoute(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.EXCESSBYROUTE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRouteRater::rateExcessByAge(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.EXCESSBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRouteRater::rateLoadingByRoute(const ApacBrokerRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ROUTE.LOADINGBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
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
