// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerHoldRater::BrokerHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker hold");
    }
}

double BrokerHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerHoldRater::baseRate(const BrokerHoldInput& in) const {
    const double rate = lookup("BROKER_HOLD.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> BrokerHoldRater::validate(const BrokerHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double BrokerHoldRater::rateDiscountByClass(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.DISCOUNTBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerHoldRater::rateBrokerage(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.BROKERAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerHoldRater::rateLoadingByAge(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.LOADINGBYAGE", 0.85);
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

double BrokerHoldRater::rateLoadingForTerm(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerHoldRater::rateSurchargeForPeril(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.SURCHARGEFORPERIL", 1.25);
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

double BrokerHoldRater::rateExcessByRoute(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.EXCESSBYROUTE", 1.10);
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

double BrokerHoldRater::rateExcess(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.EXCESS", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerHoldRater::rateCommissionByRoute(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.COMMISSIONBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerHoldRater::rateBrokerageByAge(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.BROKERAGEBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerHoldRater::rateDiscountByRoute(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.DISCOUNTBYROUTE", 1.10);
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

double BrokerHoldRater::rateSurchargeForTerm(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.SURCHARGEFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerHoldRater::rateDiscountForTerm(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.DISCOUNTFORTERM", 0.95);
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

double BrokerHoldRater::rateReserve(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.RESERVE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerHoldRater::rateBrokerageByClass(const BrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_HOLD.BROKERAGEBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
