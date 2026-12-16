// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineRetrocessionRater::AmerMarineRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine retrocession");
    }
}

double AmerMarineRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineRetrocessionRater::baseRate(const AmerMarineRetrocessionInput& in) const {
    const double rate = lookup("AMER_MARINE_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerMarineRetrocessionRater::validate(const AmerMarineRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerMarineRetrocessionRater::rateDiscountByRoute(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.DISCOUNTBYROUTE", 1.10);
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

double AmerMarineRetrocessionRater::rateLevyByAge(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.LEVYBYAGE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRetrocessionRater::rateCommissionForPeril(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.COMMISSIONFORPERIL", 0.95);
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

double AmerMarineRetrocessionRater::rateBrokerageForPeril(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.BROKERAGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRetrocessionRater::rateBrokerageForTerm(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.BROKERAGEFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRetrocessionRater::rateLoadingByClass(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.LOADINGBYCLASS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRetrocessionRater::rateExcessByAge(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.EXCESSBYAGE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRetrocessionRater::rateBrokerageByRoute(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.BROKERAGEBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRetrocessionRater::rateExcess(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.EXCESS", 1.10);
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

double AmerMarineRetrocessionRater::rateCommission(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.COMMISSION", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRetrocessionRater::rateLevy(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.LEVY", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRetrocessionRater::rateSurchargeByRoute(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.SURCHARGEBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineRetrocessionRater::rateCommissionByAge(const AmerMarineRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_RETROCESSION.COMMISSIONBYAGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
