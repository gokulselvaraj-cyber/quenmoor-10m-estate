// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoRecoveryRater::ApacCargoRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo recovery");
    }
}

double ApacCargoRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoRecoveryRater::baseRate(const ApacCargoRecoveryInput& in) const {
    const double rate = lookup("APAC_CARGO_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacCargoRecoveryRater::validate(const ApacCargoRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacCargoRecoveryRater::rateExcessForPeril(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.EXCESSFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRecoveryRater::rateLoadingByRoute(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.LOADINGBYROUTE", 1.00);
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

double ApacCargoRecoveryRater::rateDiscount(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.DISCOUNT", 1.25);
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

double ApacCargoRecoveryRater::rateBrokerageByAge(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.BROKERAGEBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRecoveryRater::rateExcessByRoute(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.EXCESSBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRecoveryRater::rateLevyByRoute(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.LEVYBYROUTE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRecoveryRater::rateSurchargeForPeril(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.SURCHARGEFORPERIL", 0.95);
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

double ApacCargoRecoveryRater::rateBrokerageByClass(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.BROKERAGEBYCLASS", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRecoveryRater::rateExcessForTerm(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.EXCESSFORTERM", 1.00);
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

double ApacCargoRecoveryRater::rateBrokerageByRoute(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.BROKERAGEBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRecoveryRater::rateBrokerageForPeril(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRecoveryRater::rateLoadingForTerm(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.LOADINGFORTERM", 0.95);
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

double ApacCargoRecoveryRater::rateExcessByAge(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.EXCESSBYAGE", 1.25);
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

double ApacCargoRecoveryRater::rateDiscountForPeril(const ApacCargoRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RECOVERY.DISCOUNTFORPERIL", 1.00);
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
