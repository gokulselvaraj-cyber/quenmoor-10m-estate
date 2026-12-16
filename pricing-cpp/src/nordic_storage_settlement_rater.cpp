// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageSettlementRater::NordicStorageSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage settlement");
    }
}

double NordicStorageSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageSettlementRater::baseRate(const NordicStorageSettlementInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_SETTLEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicStorageSettlementRater::validate(const NordicStorageSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicStorageSettlementRater::rateExcessByClass(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.EXCESSBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSettlementRater::rateDiscountByClass(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.DISCOUNTBYCLASS", 1.25);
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

double NordicStorageSettlementRater::rateCommissionForPeril(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.COMMISSIONFORPERIL", 1.25);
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

double NordicStorageSettlementRater::rateReserve(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.RESERVE", 0.95);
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

double NordicStorageSettlementRater::rateCommissionByAge(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSettlementRater::rateLevyForTerm(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.LEVYFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSettlementRater::rateReserveByAge(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.RESERVEBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSettlementRater::rateExcessForTerm(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.EXCESSFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSettlementRater::rateSurchargeForTerm(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.SURCHARGEFORTERM", 0.95);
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

double NordicStorageSettlementRater::rateSurcharge(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.SURCHARGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSettlementRater::rateReserveByRoute(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.RESERVEBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSettlementRater::rateCommissionByRoute(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.COMMISSIONBYROUTE", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSettlementRater::rateLevyByRoute(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.LEVYBYROUTE", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageSettlementRater::rateLevyByAge(const NordicStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_SETTLEMENT.LEVYBYAGE", 0.95);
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

}  // namespace qnm::pricing
