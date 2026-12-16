// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_clause_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityClauseRater::NordicLiabilityClauseRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability clause");
    }
}

double NordicLiabilityClauseRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityClauseRater::baseRate(const NordicLiabilityClauseInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_CLAUSE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicLiabilityClauseRater::validate(const NordicLiabilityClauseInput& in) const {
    std::vector<std::string> problems;
    if (in.clause_no.empty()) problems.emplace_back("clause no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicLiabilityClauseRater::rateReserveForPeril(const NordicLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAUSE.RESERVEFORPERIL", 0.95);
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

double NordicLiabilityClauseRater::rateSurcharge(const NordicLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAUSE.SURCHARGE", 1.25);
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

double NordicLiabilityClauseRater::rateReserveForTerm(const NordicLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAUSE.RESERVEFORTERM", 0.85);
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

double NordicLiabilityClauseRater::rateSurchargeByRoute(const NordicLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAUSE.SURCHARGEBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityClauseRater::rateReserveByRoute(const NordicLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAUSE.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityClauseRater::rateLoadingByRoute(const NordicLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAUSE.LOADINGBYROUTE", 0.95);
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

double NordicLiabilityClauseRater::rateExcess(const NordicLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAUSE.EXCESS", 1.10);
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

double NordicLiabilityClauseRater::rateSurchargeByClass(const NordicLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAUSE.SURCHARGEBYCLASS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityClauseRater::rateBrokerageForPeril(const NordicLiabilityClauseInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CLAUSE.BROKERAGEFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
