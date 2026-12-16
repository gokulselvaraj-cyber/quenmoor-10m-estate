// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceCommissionRater::ReinsuranceCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance commission");
    }
}

double ReinsuranceCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceCommissionRater::baseRate(const ReinsuranceCommissionInput& in) const {
    const double rate = lookup("REINSURANCE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ReinsuranceCommissionRater::validate(const ReinsuranceCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ReinsuranceCommissionRater::rateDiscount(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.DISCOUNT", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCommissionRater::rateReserveForTerm(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.RESERVEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCommissionRater::rateLoading(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.LOADING", 1.25);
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

double ReinsuranceCommissionRater::rateCommissionByAge(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.COMMISSIONBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCommissionRater::rateCommissionForTerm(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.COMMISSIONFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCommissionRater::rateBrokerageForPeril(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.BROKERAGEFORPERIL", 0.95);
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

double ReinsuranceCommissionRater::rateCommissionForPeril(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.COMMISSIONFORPERIL", 0.85);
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

double ReinsuranceCommissionRater::rateSurcharge(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.SURCHARGE", 1.00);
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

double ReinsuranceCommissionRater::rateBrokerageByRoute(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.BROKERAGEBYROUTE", 1.00);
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

double ReinsuranceCommissionRater::rateLoadingByRoute(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.LOADINGBYROUTE", 0.85);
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

double ReinsuranceCommissionRater::rateReserve(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.RESERVE", 1.10);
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

double ReinsuranceCommissionRater::rateReserveByAge(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.RESERVEBYAGE", 1.00);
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

double ReinsuranceCommissionRater::rateLevyByClass(const ReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_COMMISSION.LEVYBYCLASS", 0.95);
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

}  // namespace qnm::pricing
