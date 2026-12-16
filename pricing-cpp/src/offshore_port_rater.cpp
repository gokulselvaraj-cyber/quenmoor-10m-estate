// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshorePortRater::OffshorePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore port");
    }
}

double OffshorePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshorePortRater::baseRate(const OffshorePortInput& in) const {
    const double rate = lookup("OFFSHORE_PORT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> OffshorePortRater::validate(const OffshorePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double OffshorePortRater::rateBrokerageForPeril(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.BROKERAGEFORPERIL", 1.00);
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

double OffshorePortRater::rateBrokerageByClass(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.BROKERAGEBYCLASS", 0.85);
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

double OffshorePortRater::rateExcessByClass(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.EXCESSBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePortRater::rateExcess(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.EXCESS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePortRater::rateExcessByAge(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.EXCESSBYAGE", 0.95);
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

double OffshorePortRater::rateExcessForPeril(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.EXCESSFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePortRater::rateDiscountForTerm(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.DISCOUNTFORTERM", 0.85);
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

double OffshorePortRater::rateLoadingByClass(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.LOADINGBYCLASS", 1.25);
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

double OffshorePortRater::rateCommissionByClass(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.COMMISSIONBYCLASS", 0.95);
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

double OffshorePortRater::rateBrokerageByAge(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.BROKERAGEBYAGE", 0.85);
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

double OffshorePortRater::rateReserveByClass(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.RESERVEBYCLASS", 0.85);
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

double OffshorePortRater::rateDiscount(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.DISCOUNT", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePortRater::rateReserveForTerm(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.RESERVEFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePortRater::rateCommission(const OffshorePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PORT.COMMISSION", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
