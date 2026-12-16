// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetQuoteRater::EmeaFleetQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet quote");
    }
}

double EmeaFleetQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetQuoteRater::baseRate(const EmeaFleetQuoteInput& in) const {
    const double rate = lookup("EMEA_FLEET_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaFleetQuoteRater::validate(const EmeaFleetQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaFleetQuoteRater::rateLevyByRoute(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.LEVYBYROUTE", 1.00);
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

double EmeaFleetQuoteRater::rateBrokerageByAge(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.BROKERAGEBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetQuoteRater::rateDiscount(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.DISCOUNT", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetQuoteRater::rateSurchargeByClass(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.SURCHARGEBYCLASS", 1.10);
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

double EmeaFleetQuoteRater::rateSurcharge(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.SURCHARGE", 1.25);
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

double EmeaFleetQuoteRater::rateCommissionByAge(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.COMMISSIONBYAGE", 0.95);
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

double EmeaFleetQuoteRater::rateBrokerageForPeril(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.BROKERAGEFORPERIL", 0.85);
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

double EmeaFleetQuoteRater::rateLoading(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.LOADING", 1.10);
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

double EmeaFleetQuoteRater::rateSurchargeForPeril(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.SURCHARGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetQuoteRater::rateReserveByClass(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.RESERVEBYCLASS", 0.85);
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

double EmeaFleetQuoteRater::rateExcess(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.EXCESS", 1.25);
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

double EmeaFleetQuoteRater::rateSurchargeForTerm(const EmeaFleetQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_QUOTE.SURCHARGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
