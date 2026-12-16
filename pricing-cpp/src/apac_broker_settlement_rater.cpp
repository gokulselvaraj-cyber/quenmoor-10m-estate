// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerSettlementRater::ApacBrokerSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker settlement");
    }
}

double ApacBrokerSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerSettlementRater::baseRate(const ApacBrokerSettlementInput& in) const {
    const double rate = lookup("APAC_BROKER_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacBrokerSettlementRater::validate(const ApacBrokerSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacBrokerSettlementRater::rateDiscount(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.DISCOUNT", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSettlementRater::rateCommissionByRoute(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.COMMISSIONBYROUTE", 0.85);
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

double ApacBrokerSettlementRater::rateSurchargeByAge(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.SURCHARGEBYAGE", 0.85);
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

double ApacBrokerSettlementRater::rateLevyByClass(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.LEVYBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSettlementRater::rateLoadingByRoute(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.LOADINGBYROUTE", 1.25);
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

double ApacBrokerSettlementRater::rateLevyByAge(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.LEVYBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSettlementRater::rateBrokerageByClass(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.BROKERAGEBYCLASS", 1.10);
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

double ApacBrokerSettlementRater::rateExcess(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.EXCESS", 0.85);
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

double ApacBrokerSettlementRater::rateBrokerageForTerm(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.BROKERAGEFORTERM", 1.10);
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

double ApacBrokerSettlementRater::rateLoading(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.LOADING", 0.85);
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

double ApacBrokerSettlementRater::rateCommission(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.COMMISSION", 1.25);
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

double ApacBrokerSettlementRater::rateBrokerageByAge(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.BROKERAGEBYAGE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSettlementRater::rateCommissionForTerm(const ApacBrokerSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SETTLEMENT.COMMISSIONFORTERM", 1.25);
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

}  // namespace qnm::pricing
