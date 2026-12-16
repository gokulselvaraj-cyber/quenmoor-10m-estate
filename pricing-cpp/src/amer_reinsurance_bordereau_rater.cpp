// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceBordereauRater::AmerReinsuranceBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance bordereau");
    }
}

double AmerReinsuranceBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceBordereauRater::baseRate(const AmerReinsuranceBordereauInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerReinsuranceBordereauRater::validate(const AmerReinsuranceBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerReinsuranceBordereauRater::rateLoadingByClass(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.LOADINGBYCLASS", 1.00);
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

double AmerReinsuranceBordereauRater::rateDiscount(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.DISCOUNT", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceBordereauRater::rateCommissionForTerm(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.COMMISSIONFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceBordereauRater::rateReserve(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.RESERVE", 0.85);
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

double AmerReinsuranceBordereauRater::rateReserveByAge(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.RESERVEBYAGE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceBordereauRater::rateBrokerageByClass(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.BROKERAGEBYCLASS", 0.85);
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

double AmerReinsuranceBordereauRater::rateSurchargeByAge(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.SURCHARGEBYAGE", 1.25);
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

double AmerReinsuranceBordereauRater::rateReserveForTerm(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.RESERVEFORTERM", 1.00);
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

double AmerReinsuranceBordereauRater::rateLevyForPeril(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.LEVYFORPERIL", 1.25);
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

double AmerReinsuranceBordereauRater::rateExcessForTerm(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.EXCESSFORTERM", 0.85);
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

double AmerReinsuranceBordereauRater::rateDiscountForTerm(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.DISCOUNTFORTERM", 1.10);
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

double AmerReinsuranceBordereauRater::rateCommissionByClass(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.COMMISSIONBYCLASS", 0.85);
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

double AmerReinsuranceBordereauRater::rateExcessByRoute(const AmerReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_BORDEREAU.EXCESSBYROUTE", 1.00);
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

}  // namespace qnm::pricing
