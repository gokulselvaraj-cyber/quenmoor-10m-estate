// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerPremiumRater::ApacBrokerPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker premium");
    }
}

double ApacBrokerPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerPremiumRater::baseRate(const ApacBrokerPremiumInput& in) const {
    const double rate = lookup("APAC_BROKER_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacBrokerPremiumRater::validate(const ApacBrokerPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacBrokerPremiumRater::rateBrokerageByClass(const ApacBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PREMIUM.BROKERAGEBYCLASS", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPremiumRater::rateLevyForPeril(const ApacBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PREMIUM.LEVYFORPERIL", 1.25);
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

double ApacBrokerPremiumRater::rateSurchargeForTerm(const ApacBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PREMIUM.SURCHARGEFORTERM", 0.85);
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

double ApacBrokerPremiumRater::rateReserveByClass(const ApacBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PREMIUM.RESERVEBYCLASS", 1.25);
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

double ApacBrokerPremiumRater::rateDiscountByRoute(const ApacBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PREMIUM.DISCOUNTBYROUTE", 1.10);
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

double ApacBrokerPremiumRater::rateCommissionForPeril(const ApacBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PREMIUM.COMMISSIONFORPERIL", 1.00);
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

double ApacBrokerPremiumRater::rateLoadingByClass(const ApacBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PREMIUM.LOADINGBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPremiumRater::rateLoadingForPeril(const ApacBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PREMIUM.LOADINGFORPERIL", 1.25);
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

double ApacBrokerPremiumRater::rateDiscountForPeril(const ApacBrokerPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PREMIUM.DISCOUNTFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
