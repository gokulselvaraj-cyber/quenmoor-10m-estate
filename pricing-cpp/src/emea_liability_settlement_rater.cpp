// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilitySettlementRater::EmeaLiabilitySettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability settlement");
    }
}

double EmeaLiabilitySettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilitySettlementRater::baseRate(const EmeaLiabilitySettlementInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaLiabilitySettlementRater::validate(const EmeaLiabilitySettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaLiabilitySettlementRater::rateReserveForPeril(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.RESERVEFORPERIL", 1.00);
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

double EmeaLiabilitySettlementRater::rateLevyForTerm(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.LEVYFORTERM", 0.85);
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

double EmeaLiabilitySettlementRater::rateDiscountByClass(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.DISCOUNTBYCLASS", 0.95);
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

double EmeaLiabilitySettlementRater::rateBrokerageForPeril(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.BROKERAGEFORPERIL", 1.00);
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

double EmeaLiabilitySettlementRater::rateDiscountForPeril(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.DISCOUNTFORPERIL", 0.85);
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

double EmeaLiabilitySettlementRater::rateBrokerageByAge(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.BROKERAGEBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySettlementRater::rateLevyForPeril(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.LEVYFORPERIL", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySettlementRater::rateDiscountByAge(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.DISCOUNTBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySettlementRater::rateCommission(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.COMMISSION", 1.10);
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

double EmeaLiabilitySettlementRater::rateSurchargeForPeril(const EmeaLiabilitySettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SETTLEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
