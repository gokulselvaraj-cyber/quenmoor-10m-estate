// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_recovery_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineRecoveryRater::ApacMarineRecoveryRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine recovery");
    }
}

double ApacMarineRecoveryRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineRecoveryRater::baseRate(const ApacMarineRecoveryInput& in) const {
    const double rate = lookup("APAC_MARINE_RECOVERY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacMarineRecoveryRater::validate(const ApacMarineRecoveryInput& in) const {
    std::vector<std::string> problems;
    if (in.recovery_no.empty()) problems.emplace_back("recovery no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacMarineRecoveryRater::rateReserveByAge(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.RESERVEBYAGE", 1.00);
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

double ApacMarineRecoveryRater::rateLevyForTerm(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.LEVYFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRecoveryRater::rateLoadingForTerm(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.LOADINGFORTERM", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRecoveryRater::rateReserve(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.RESERVE", 1.25);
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

double ApacMarineRecoveryRater::rateCommission(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.COMMISSION", 1.25);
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

double ApacMarineRecoveryRater::rateExcess(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.EXCESS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRecoveryRater::rateLoadingForPeril(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.LOADINGFORPERIL", 1.00);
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

double ApacMarineRecoveryRater::rateLevyByClass(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.LEVYBYCLASS", 0.85);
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

double ApacMarineRecoveryRater::rateBrokerageForPeril(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.BROKERAGEFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRecoveryRater::rateCommissionForTerm(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.COMMISSIONFORTERM", 0.95);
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

double ApacMarineRecoveryRater::rateReserveForTerm(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.RESERVEFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineRecoveryRater::rateSurcharge(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.SURCHARGE", 1.25);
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

double ApacMarineRecoveryRater::rateReserveByRoute(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.RESERVEBYROUTE", 0.95);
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

double ApacMarineRecoveryRater::rateExcessForTerm(const ApacMarineRecoveryInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_RECOVERY.EXCESSFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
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
