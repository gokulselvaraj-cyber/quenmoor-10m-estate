// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_marine_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerMarineSettlementRater::AmerMarineSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer marine settlement");
    }
}

double AmerMarineSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerMarineSettlementRater::baseRate(const AmerMarineSettlementInput& in) const {
    const double rate = lookup("AMER_MARINE_SETTLEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> AmerMarineSettlementRater::validate(const AmerMarineSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double AmerMarineSettlementRater::rateLoading(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.LOADING", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateReserve(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.RESERVE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateDiscount(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.DISCOUNT", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateSurchargeForTerm(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.SURCHARGEFORTERM", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateExcessForPeril(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.EXCESSFORPERIL", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateLevyByAge(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.LEVYBYAGE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateDiscountByRoute(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.DISCOUNTBYROUTE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateCommissionForTerm(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.COMMISSIONFORTERM", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateDiscountForTerm(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.DISCOUNTFORTERM", 0.95);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateLoadingForPeril(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.LOADINGFORPERIL", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateLevyByClass(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.LEVYBYCLASS", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateBrokerageByAge(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.BROKERAGEBYAGE", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerMarineSettlementRater::rateReserveByAge(const AmerMarineSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_MARINE_SETTLEMENT.RESERVEBYAGE", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
