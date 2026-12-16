// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitClauseRater::EmeaTransitClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit clause");
    }
}

double EmeaTransitClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitClauseRater::baseRate(const EmeaTransitClauseInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaTransitClauseRater::validate(const EmeaTransitClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaTransitClauseRater::rateCommission(const EmeaTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAUSE.COMMISSION", 1.00);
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

double EmeaTransitClauseRater::rateExcessForTerm(const EmeaTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAUSE.EXCESSFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClauseRater::rateCommissionByClass(const EmeaTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAUSE.COMMISSIONBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitClauseRater::rateBrokerageForPeril(const EmeaTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAUSE.BROKERAGEFORPERIL", 1.10);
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

double EmeaTransitClauseRater::rateExcessByAge(const EmeaTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAUSE.EXCESSBYAGE", 0.95);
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

double EmeaTransitClauseRater::rateExcessByClass(const EmeaTransitClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CLAUSE.EXCESSBYCLASS", 1.10);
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

}  // namespace qnm::pricing
