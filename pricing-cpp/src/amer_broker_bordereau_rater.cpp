// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerBordereauRater::AmerBrokerBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker bordereau");
    }
}

double AmerBrokerBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerBordereauRater::baseRate(const AmerBrokerBordereauInput& in) const {
    const double rate = lookup("AMER_BROKER_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerBrokerBordereauRater::validate(const AmerBrokerBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerBrokerBordereauRater::rateReserveForPeril(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.RESERVEFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerBordereauRater::rateSurchargeForTerm(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.SURCHARGEFORTERM", 0.95);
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

double AmerBrokerBordereauRater::rateReserve(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.RESERVE", 1.10);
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

double AmerBrokerBordereauRater::rateLoadingByRoute(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.LOADINGBYROUTE", 1.00);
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

double AmerBrokerBordereauRater::rateBrokerageByAge(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.BROKERAGEBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerBordereauRater::rateLevy(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.LEVY", 1.10);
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

double AmerBrokerBordereauRater::rateSurcharge(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.SURCHARGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerBordereauRater::rateDiscountByClass(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.DISCOUNTBYCLASS", 0.85);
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

double AmerBrokerBordereauRater::rateLoading(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.LOADING", 0.85);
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

double AmerBrokerBordereauRater::rateCommission(const AmerBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_BORDEREAU.COMMISSION", 1.10);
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

}  // namespace qnm::pricing
