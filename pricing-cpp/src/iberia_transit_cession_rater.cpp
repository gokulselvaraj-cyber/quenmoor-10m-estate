// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitCessionRater::IberiaTransitCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit cession");
    }
}

double IberiaTransitCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitCessionRater::baseRate(const IberiaTransitCessionInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_CESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaTransitCessionRater::validate(const IberiaTransitCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaTransitCessionRater::rateSurcharge(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.SURCHARGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCessionRater::rateBrokerageForPeril(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.BROKERAGEFORPERIL", 0.85);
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

double IberiaTransitCessionRater::rateExcessByClass(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.EXCESSBYCLASS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCessionRater::rateExcessForTerm(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.EXCESSFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCessionRater::rateDiscountForTerm(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCessionRater::rateCommissionByAge(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.COMMISSIONBYAGE", 0.95);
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

double IberiaTransitCessionRater::rateCommissionForPeril(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.COMMISSIONFORPERIL", 0.85);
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

double IberiaTransitCessionRater::rateDiscountByClass(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.DISCOUNTBYCLASS", 1.25);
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

double IberiaTransitCessionRater::rateExcessForPeril(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCessionRater::rateReserveByAge(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.RESERVEBYAGE", 1.00);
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

double IberiaTransitCessionRater::rateLevyByAge(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.LEVYBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitCessionRater::rateLoading(const IberiaTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_CESSION.LOADING", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
