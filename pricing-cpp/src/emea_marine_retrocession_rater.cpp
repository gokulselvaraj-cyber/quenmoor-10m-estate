// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineRetrocessionRater::EmeaMarineRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine retrocession");
    }
}

double EmeaMarineRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineRetrocessionRater::baseRate(const EmeaMarineRetrocessionInput& in) const {
    const double rate = lookup("EMEA_MARINE_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaMarineRetrocessionRater::validate(const EmeaMarineRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double EmeaMarineRetrocessionRater::rateExcessByClass(const EmeaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RETROCESSION.EXCESSBYCLASS", 1.00);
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

double EmeaMarineRetrocessionRater::rateLevyByClass(const EmeaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RETROCESSION.LEVYBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRetrocessionRater::rateSurchargeByRoute(const EmeaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RETROCESSION.SURCHARGEBYROUTE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRetrocessionRater::rateSurchargeByAge(const EmeaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RETROCESSION.SURCHARGEBYAGE", 0.95);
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

double EmeaMarineRetrocessionRater::rateSurchargeForTerm(const EmeaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RETROCESSION.SURCHARGEFORTERM", 1.10);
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

double EmeaMarineRetrocessionRater::rateReserveForPeril(const EmeaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RETROCESSION.RESERVEFORPERIL", 1.00);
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

double EmeaMarineRetrocessionRater::rateCommissionByAge(const EmeaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RETROCESSION.COMMISSIONBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineRetrocessionRater::rateLoading(const EmeaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RETROCESSION.LOADING", 1.00);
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

double EmeaMarineRetrocessionRater::rateBrokerageByAge(const EmeaMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_RETROCESSION.BROKERAGEBYAGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
