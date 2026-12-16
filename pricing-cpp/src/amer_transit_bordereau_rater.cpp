// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitBordereauRater::AmerTransitBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit bordereau");
    }
}

double AmerTransitBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitBordereauRater::baseRate(const AmerTransitBordereauInput& in) const {
    const double rate = lookup("AMER_TRANSIT_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerTransitBordereauRater::validate(const AmerTransitBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double AmerTransitBordereauRater::rateLoading(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.LOADING", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitBordereauRater::rateSurchargeByAge(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.SURCHARGEBYAGE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitBordereauRater::rateCommissionByRoute(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.COMMISSIONBYROUTE", 0.95);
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

double AmerTransitBordereauRater::rateLevyByClass(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.LEVYBYCLASS", 1.10);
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

double AmerTransitBordereauRater::rateSurchargeForPeril(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.SURCHARGEFORPERIL", 1.00);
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

double AmerTransitBordereauRater::rateReserveForTerm(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.RESERVEFORTERM", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitBordereauRater::rateBrokerageByRoute(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.BROKERAGEBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitBordereauRater::rateLoadingForPeril(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.LOADINGFORPERIL", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitBordereauRater::rateDiscount(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.DISCOUNT", 1.25);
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

double AmerTransitBordereauRater::rateBrokerageByAge(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.BROKERAGEBYAGE", 0.95);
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

double AmerTransitBordereauRater::rateDiscountByRoute(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.DISCOUNTBYROUTE", 0.85);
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

double AmerTransitBordereauRater::rateCommissionByAge(const AmerTransitBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_BORDEREAU.COMMISSIONBYAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
