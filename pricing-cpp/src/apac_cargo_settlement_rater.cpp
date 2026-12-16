// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoSettlementRater::ApacCargoSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo settlement");
    }
}

double ApacCargoSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoSettlementRater::baseRate(const ApacCargoSettlementInput& in) const {
    const double rate = lookup("APAC_CARGO_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacCargoSettlementRater::validate(const ApacCargoSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacCargoSettlementRater::rateSurchargeByClass(const ApacCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SETTLEMENT.SURCHARGEBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSettlementRater::rateLevyForPeril(const ApacCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SETTLEMENT.LEVYFORPERIL", 0.95);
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

double ApacCargoSettlementRater::rateCommissionByAge(const ApacCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SETTLEMENT.COMMISSIONBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSettlementRater::rateLevy(const ApacCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SETTLEMENT.LEVY", 0.85);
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

double ApacCargoSettlementRater::rateLoadingForPeril(const ApacCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SETTLEMENT.LOADINGFORPERIL", 0.85);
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

double ApacCargoSettlementRater::rateReserveByAge(const ApacCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SETTLEMENT.RESERVEBYAGE", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSettlementRater::rateCommission(const ApacCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SETTLEMENT.COMMISSION", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSettlementRater::rateExcess(const ApacCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SETTLEMENT.EXCESS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSettlementRater::rateSurchargeForTerm(const ApacCargoSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SETTLEMENT.SURCHARGEFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
