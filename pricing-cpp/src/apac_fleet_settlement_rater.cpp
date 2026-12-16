// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetSettlementRater::ApacFleetSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet settlement");
    }
}

double ApacFleetSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetSettlementRater::baseRate(const ApacFleetSettlementInput& in) const {
    const double rate = lookup("APAC_FLEET_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacFleetSettlementRater::validate(const ApacFleetSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacFleetSettlementRater::rateBrokerageByClass(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.BROKERAGEBYCLASS", 0.95);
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

double ApacFleetSettlementRater::rateReserveByRoute(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.RESERVEBYROUTE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSettlementRater::rateBrokerageByAge(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.BROKERAGEBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSettlementRater::rateDiscountForPeril(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.DISCOUNTFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSettlementRater::rateSurchargeByClass(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.SURCHARGEBYCLASS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSettlementRater::rateLevyForTerm(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.LEVYFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSettlementRater::rateLoadingByRoute(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.LOADINGBYROUTE", 0.85);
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

double ApacFleetSettlementRater::rateExcessByClass(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.EXCESSBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSettlementRater::rateLoadingByClass(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.LOADINGBYCLASS", 1.10);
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

double ApacFleetSettlementRater::rateLoadingForPeril(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.LOADINGFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSettlementRater::rateSurchargeForPeril(const ApacFleetSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SETTLEMENT.SURCHARGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
