// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerSettlementRater::BrokerSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker settlement");
    }
}

double BrokerSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerSettlementRater::baseRate(const BrokerSettlementInput& in) const {
    const double rate = lookup("BROKER_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> BrokerSettlementRater::validate(const BrokerSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double BrokerSettlementRater::rateLoadingByClass(const BrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SETTLEMENT.LOADINGBYCLASS", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSettlementRater::rateBrokerage(const BrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SETTLEMENT.BROKERAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSettlementRater::rateSurchargeByAge(const BrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SETTLEMENT.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSettlementRater::rateCommissionForPeril(const BrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SETTLEMENT.COMMISSIONFORPERIL", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSettlementRater::rateCommissionByClass(const BrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SETTLEMENT.COMMISSIONBYCLASS", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSettlementRater::rateSurchargeByClass(const BrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SETTLEMENT.SURCHARGEBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSettlementRater::rateLoadingForTerm(const BrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SETTLEMENT.LOADINGFORTERM", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSettlementRater::rateLevyByRoute(const BrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SETTLEMENT.LEVYBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSettlementRater::rateLevyForTerm(const BrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SETTLEMENT.LEVYFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
