// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityAllocationRater::EmeaLiabilityAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability allocation");
    }
}

double EmeaLiabilityAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityAllocationRater::baseRate(const EmeaLiabilityAllocationInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaLiabilityAllocationRater::validate(const EmeaLiabilityAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaLiabilityAllocationRater::rateSurchargeByClass(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAllocationRater::rateBrokerage(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.BROKERAGE", 1.10);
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

double EmeaLiabilityAllocationRater::rateSurchargeForPeril(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.SURCHARGEFORPERIL", 1.25);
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

double EmeaLiabilityAllocationRater::rateSurchargeByAge(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.SURCHARGEBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAllocationRater::rateCommission(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.COMMISSION", 0.95);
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

double EmeaLiabilityAllocationRater::rateLevyByRoute(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.LEVYBYROUTE", 1.00);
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

double EmeaLiabilityAllocationRater::rateBrokerageForPeril(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.BROKERAGEFORPERIL", 0.85);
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

double EmeaLiabilityAllocationRater::rateCommissionForPeril(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.COMMISSIONFORPERIL", 0.85);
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

double EmeaLiabilityAllocationRater::rateExcessForPeril(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.EXCESSFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAllocationRater::rateSurchargeForTerm(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.SURCHARGEFORTERM", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAllocationRater::rateExcessByRoute(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.EXCESSBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityAllocationRater::rateReserveByRoute(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.RESERVEBYROUTE", 0.95);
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

double EmeaLiabilityAllocationRater::rateReserve(const EmeaLiabilityAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ALLOCATION.RESERVE", 0.95);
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

}  // namespace qnm::pricing
