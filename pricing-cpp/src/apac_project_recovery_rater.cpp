// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectRecoveryRater::ApacProjectRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project recovery");
    }
}

double ApacProjectRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectRecoveryRater::baseRate(const ApacProjectRecoveryInput& in) const {
    const double rate = lookup("APAC_PROJECT_RECOVERY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacProjectRecoveryRater::validate(const ApacProjectRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacProjectRecoveryRater::rateCommissionByClass(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.COMMISSIONBYCLASS", 1.00);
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

double ApacProjectRecoveryRater::rateLevyByRoute(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRecoveryRater::rateLoadingByClass(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.LOADINGBYCLASS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRecoveryRater::rateLevy(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.LEVY", 1.25);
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

double ApacProjectRecoveryRater::rateReserve(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.RESERVE", 0.85);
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

double ApacProjectRecoveryRater::rateLoadingByRoute(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.LOADINGBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRecoveryRater::rateLoadingByAge(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.LOADINGBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRecoveryRater::rateLevyForPeril(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.LEVYFORPERIL", 1.00);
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

double ApacProjectRecoveryRater::rateBrokerageByAge(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.BROKERAGEBYAGE", 1.25);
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

double ApacProjectRecoveryRater::rateSurchargeByRoute(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.SURCHARGEBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRecoveryRater::rateBrokerageForPeril(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.BROKERAGEFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRecoveryRater::rateDiscountByClass(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.DISCOUNTBYCLASS", 1.25);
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

double ApacProjectRecoveryRater::rateReserveByRoute(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.RESERVEBYROUTE", 0.95);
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

double ApacProjectRecoveryRater::rateCommission(const ApacProjectRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECOVERY.COMMISSION", 0.85);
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

}  // namespace qnm::pricing
