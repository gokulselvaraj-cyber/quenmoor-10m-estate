// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetBordereauRater::IberiaFleetBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet bordereau");
    }
}

double IberiaFleetBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetBordereauRater::baseRate(const IberiaFleetBordereauInput& in) const {
    const double rate = lookup("IBERIA_FLEET_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaFleetBordereauRater::validate(const IberiaFleetBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaFleetBordereauRater::rateExcessByClass(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.EXCESSBYCLASS", 1.00);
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

double IberiaFleetBordereauRater::rateLevyByAge(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.LEVYBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBordereauRater::rateReserveForTerm(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.RESERVEFORTERM", 1.10);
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

double IberiaFleetBordereauRater::rateDiscountForPeril(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.DISCOUNTFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBordereauRater::rateLoadingByClass(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.LOADINGBYCLASS", 0.95);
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

double IberiaFleetBordereauRater::rateLevyByClass(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.LEVYBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBordereauRater::rateLevy(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.LEVY", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBordereauRater::rateLoadingForPeril(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.LOADINGFORPERIL", 1.00);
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

double IberiaFleetBordereauRater::rateBrokerageForTerm(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.BROKERAGEFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBordereauRater::rateReserve(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.RESERVE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBordereauRater::rateCommissionByRoute(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.COMMISSIONBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBordereauRater::rateLoading(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.LOADING", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetBordereauRater::rateSurchargeForTerm(const IberiaFleetBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_BORDEREAU.SURCHARGEFORTERM", 1.10);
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

}  // namespace qnm::pricing
