// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityLineslipRater::IberiaLiabilityLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability lineslip");
    }
}

double IberiaLiabilityLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityLineslipRater::baseRate(const IberiaLiabilityLineslipInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_LINESLIP.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaLiabilityLineslipRater::validate(const IberiaLiabilityLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double IberiaLiabilityLineslipRater::rateSurchargeForTerm(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.SURCHARGEFORTERM", 1.25);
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

double IberiaLiabilityLineslipRater::rateBrokerageByAge(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.BROKERAGEBYAGE", 0.85);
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

double IberiaLiabilityLineslipRater::rateExcessForTerm(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.EXCESSFORTERM", 1.00);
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

double IberiaLiabilityLineslipRater::rateDiscount(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.DISCOUNT", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLineslipRater::rateExcessByRoute(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.EXCESSBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLineslipRater::rateCommissionByClass(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.COMMISSIONBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLineslipRater::rateLoadingForPeril(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.LOADINGFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLineslipRater::rateReserveByAge(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.RESERVEBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLineslipRater::rateBrokerage(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.BROKERAGE", 0.95);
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

double IberiaLiabilityLineslipRater::rateReserveByClass(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.RESERVEBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLineslipRater::rateBrokerageByRoute(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.BROKERAGEBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLineslipRater::rateDiscountByRoute(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.DISCOUNTBYROUTE", 0.85);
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

double IberiaLiabilityLineslipRater::rateBrokerageByClass(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.BROKERAGEBYCLASS", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityLineslipRater::rateDiscountForPeril(const IberiaLiabilityLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_LINESLIP.DISCOUNTFORPERIL", 1.10);
    if (in.container_count > 1000000) {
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
