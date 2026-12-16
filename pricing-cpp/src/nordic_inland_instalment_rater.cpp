// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandInstalmentRater::NordicInlandInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland instalment");
    }
}

double NordicInlandInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandInstalmentRater::baseRate(const NordicInlandInstalmentInput& in) const {
    const double rate = lookup("NORDIC_INLAND_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicInlandInstalmentRater::validate(const NordicInlandInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double NordicInlandInstalmentRater::rateExcess(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.EXCESS", 1.10);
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

double NordicInlandInstalmentRater::rateLevy(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.LEVY", 1.00);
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

double NordicInlandInstalmentRater::rateExcessForTerm(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInstalmentRater::rateSurchargeByClass(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.SURCHARGEBYCLASS", 0.85);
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

double NordicInlandInstalmentRater::rateSurchargeByRoute(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.SURCHARGEBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInstalmentRater::rateLevyForPeril(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.LEVYFORPERIL", 0.95);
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

double NordicInlandInstalmentRater::rateBrokerageForPeril(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.BROKERAGEFORPERIL", 1.10);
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

double NordicInlandInstalmentRater::rateLoadingByClass(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.LOADINGBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInstalmentRater::rateLevyByAge(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.LEVYBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInstalmentRater::rateReserveForPeril(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.RESERVEFORPERIL", 1.00);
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

double NordicInlandInstalmentRater::rateLoadingForTerm(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.LOADINGFORTERM", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandInstalmentRater::rateCommissionByAge(const NordicInlandInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_INSTALMENT.COMMISSIONBYAGE", 1.25);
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

}  // namespace qnm::pricing
