// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoRecoveryRater::CargoRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo recovery");
    }
}

double CargoRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoRecoveryRater::baseRate(const CargoRecoveryInput& in) const {
    const double rate = lookup("CARGO_RECOVERY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> CargoRecoveryRater::validate(const CargoRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double CargoRecoveryRater::rateCommissionForTerm(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.COMMISSIONFORTERM", 0.85);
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

double CargoRecoveryRater::rateLevyByAge(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.LEVYBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRecoveryRater::rateReserveByRoute(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.RESERVEBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRecoveryRater::rateLoadingByAge(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRecoveryRater::rateExcessForTerm(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.EXCESSFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRecoveryRater::rateDiscountByAge(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.DISCOUNTBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRecoveryRater::rateBrokerageByAge(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.BROKERAGEBYAGE", 1.10);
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

double CargoRecoveryRater::rateDiscountForTerm(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.DISCOUNTFORTERM", 1.10);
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

double CargoRecoveryRater::rateReserveByAge(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.RESERVEBYAGE", 0.95);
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

double CargoRecoveryRater::rateCommissionByClass(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.COMMISSIONBYCLASS", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRecoveryRater::rateReserveForPeril(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.RESERVEFORPERIL", 0.85);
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

double CargoRecoveryRater::rateSurchargeForTerm(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.SURCHARGEFORTERM", 1.25);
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

double CargoRecoveryRater::rateDiscountByRoute(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.DISCOUNTBYROUTE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoRecoveryRater::rateSurchargeByClass(const CargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_RECOVERY.SURCHARGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
