// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineSettlementRater::ApacMarineSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine settlement");
    }
}

double ApacMarineSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineSettlementRater::baseRate(const ApacMarineSettlementInput& in) const {
    const double rate = lookup("APAC_MARINE_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacMarineSettlementRater::validate(const ApacMarineSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacMarineSettlementRater::rateDiscountByAge(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.DISCOUNTBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSettlementRater::rateExcessForPeril(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.EXCESSFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSettlementRater::rateCommission(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.COMMISSION", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSettlementRater::rateReserveForTerm(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.RESERVEFORTERM", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSettlementRater::rateDiscountForTerm(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.DISCOUNTFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSettlementRater::rateExcessByRoute(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.EXCESSBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSettlementRater::rateLoadingForPeril(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.LOADINGFORPERIL", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSettlementRater::rateBrokerage(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.BROKERAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSettlementRater::rateBrokerageByRoute(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.BROKERAGEBYROUTE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineSettlementRater::rateLoadingByRoute(const ApacMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_SETTLEMENT.LOADINGBYROUTE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
