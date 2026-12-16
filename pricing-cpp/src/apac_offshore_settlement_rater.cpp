// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreSettlementRater::ApacOffshoreSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore settlement");
    }
}

double ApacOffshoreSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreSettlementRater::baseRate(const ApacOffshoreSettlementInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacOffshoreSettlementRater::validate(const ApacOffshoreSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacOffshoreSettlementRater::rateExcessForPeril(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.EXCESSFORPERIL", 1.10);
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

double ApacOffshoreSettlementRater::rateLevy(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.LEVY", 1.25);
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

double ApacOffshoreSettlementRater::rateBrokerage(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.BROKERAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSettlementRater::rateLevyByRoute(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.LEVYBYROUTE", 1.10);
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

double ApacOffshoreSettlementRater::rateDiscountForTerm(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.DISCOUNTFORTERM", 0.95);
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

double ApacOffshoreSettlementRater::rateReserveForPeril(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.RESERVEFORPERIL", 1.10);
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

double ApacOffshoreSettlementRater::rateSurcharge(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.SURCHARGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSettlementRater::rateReserveForTerm(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.RESERVEFORTERM", 0.95);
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

double ApacOffshoreSettlementRater::rateCommission(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.COMMISSION", 1.10);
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

double ApacOffshoreSettlementRater::rateBrokerageByAge(const ApacOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SETTLEMENT.BROKERAGEBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
