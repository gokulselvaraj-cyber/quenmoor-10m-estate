// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityBordereauRater::NordicLiabilityBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability bordereau");
    }
}

double NordicLiabilityBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityBordereauRater::baseRate(const NordicLiabilityBordereauInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicLiabilityBordereauRater::validate(const NordicLiabilityBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicLiabilityBordereauRater::rateLoadingByClass(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.LOADINGBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityBordereauRater::rateLevy(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.LEVY", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityBordereauRater::rateLevyByAge(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.LEVYBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityBordereauRater::rateLoadingForPeril(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.LOADINGFORPERIL", 0.95);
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

double NordicLiabilityBordereauRater::rateSurchargeByRoute(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.SURCHARGEBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityBordereauRater::rateReserveByRoute(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.RESERVEBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityBordereauRater::rateCommissionByRoute(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.COMMISSIONBYROUTE", 1.10);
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

double NordicLiabilityBordereauRater::rateReserve(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.RESERVE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityBordereauRater::rateBrokerageByRoute(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.BROKERAGEBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityBordereauRater::rateBrokerageForPeril(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.BROKERAGEFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityBordereauRater::rateReserveByAge(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.RESERVEBYAGE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityBordereauRater::rateReserveForTerm(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.RESERVEFORTERM", 0.85);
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

double NordicLiabilityBordereauRater::rateLevyByRoute(const NordicLiabilityBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_BORDEREAU.LEVYBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
