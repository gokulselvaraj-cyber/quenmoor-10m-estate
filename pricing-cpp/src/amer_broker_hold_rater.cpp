// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_hold_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerHoldRater::AmerBrokerHoldRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker hold");
    }
}

double AmerBrokerHoldRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerHoldRater::baseRate(const AmerBrokerHoldInput& in) const {
    const double rate = lookup("AMER_BROKER_HOLD.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerBrokerHoldRater::validate(const AmerBrokerHoldInput& in) const {
    std::vector<std::string> problems;
    if (in.hold_no.empty()) problems.emplace_back("hold no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double AmerBrokerHoldRater::rateBrokerageByClass(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.BROKERAGEBYCLASS", 0.95);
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

double AmerBrokerHoldRater::rateBrokerageForTerm(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.BROKERAGEFORTERM", 0.95);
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

double AmerBrokerHoldRater::rateReserveByAge(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.RESERVEBYAGE", 0.85);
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

double AmerBrokerHoldRater::rateCommissionByAge(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.COMMISSIONBYAGE", 1.00);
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

double AmerBrokerHoldRater::rateCommission(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.COMMISSION", 0.85);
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

double AmerBrokerHoldRater::rateSurchargeByAge(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.SURCHARGEBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerHoldRater::rateLevyByAge(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.LEVYBYAGE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerHoldRater::rateLevyByRoute(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.LEVYBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerHoldRater::rateLevyForPeril(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.LEVYFORPERIL", 1.10);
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

double AmerBrokerHoldRater::rateExcessByAge(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.EXCESSBYAGE", 0.95);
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

double AmerBrokerHoldRater::rateLevy(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.LEVY", 1.10);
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

double AmerBrokerHoldRater::rateSurcharge(const AmerBrokerHoldInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_HOLD.SURCHARGE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
