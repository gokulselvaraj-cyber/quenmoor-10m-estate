// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreSettlementRater::AmerOffshoreSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore settlement");
    }
}

double AmerOffshoreSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreSettlementRater::baseRate(const AmerOffshoreSettlementInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerOffshoreSettlementRater::validate(const AmerOffshoreSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerOffshoreSettlementRater::rateCommissionByAge(const AmerOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SETTLEMENT.COMMISSIONBYAGE", 0.95);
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

double AmerOffshoreSettlementRater::rateExcessForTerm(const AmerOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SETTLEMENT.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreSettlementRater::rateSurchargeForPeril(const AmerOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SETTLEMENT.SURCHARGEFORPERIL", 1.00);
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

double AmerOffshoreSettlementRater::rateBrokerageByClass(const AmerOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SETTLEMENT.BROKERAGEBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreSettlementRater::rateLoadingByAge(const AmerOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SETTLEMENT.LOADINGBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreSettlementRater::rateCommissionByClass(const AmerOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SETTLEMENT.COMMISSIONBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
