// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceClauseRater::ReinsuranceClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance clause");
    }
}

double ReinsuranceClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceClauseRater::baseRate(const ReinsuranceClauseInput& in) const {
    const double rate = lookup("REINSURANCE_CLAUSE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ReinsuranceClauseRater::validate(const ReinsuranceClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ReinsuranceClauseRater::rateExcess(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.EXCESS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceClauseRater::rateBrokerage(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.BROKERAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceClauseRater::rateSurchargeForPeril(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.SURCHARGEFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceClauseRater::rateLoadingByClass(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.LOADINGBYCLASS", 1.10);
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

double ReinsuranceClauseRater::rateSurchargeForTerm(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.SURCHARGEFORTERM", 1.10);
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

double ReinsuranceClauseRater::rateSurchargeByClass(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceClauseRater::rateSurchargeByAge(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.SURCHARGEBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceClauseRater::rateExcessByClass(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.EXCESSBYCLASS", 1.10);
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

double ReinsuranceClauseRater::rateDiscountByRoute(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceClauseRater::rateCommissionByAge(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.COMMISSIONBYAGE", 1.25);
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

double ReinsuranceClauseRater::rateDiscountByClass(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.DISCOUNTBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceClauseRater::rateReserveByAge(const ReinsuranceClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CLAUSE.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
