// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_liability_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerLiabilityRetrocessionRater::AmerLiabilityRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer liability retrocession");
    }
}

double AmerLiabilityRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerLiabilityRetrocessionRater::baseRate(const AmerLiabilityRetrocessionInput& in) const {
    const double rate = lookup("AMER_LIABILITY_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerLiabilityRetrocessionRater::validate(const AmerLiabilityRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerLiabilityRetrocessionRater::rateReserveForPeril(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.RESERVEFORPERIL", 1.00);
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

double AmerLiabilityRetrocessionRater::rateSurchargeByAge(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.SURCHARGEBYAGE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRetrocessionRater::rateReserveForTerm(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.RESERVEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRetrocessionRater::rateCommissionForTerm(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.COMMISSIONFORTERM", 1.10);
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

double AmerLiabilityRetrocessionRater::rateSurchargeByRoute(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.SURCHARGEBYROUTE", 0.95);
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

double AmerLiabilityRetrocessionRater::rateSurcharge(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.SURCHARGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRetrocessionRater::rateBrokerageByClass(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.BROKERAGEBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRetrocessionRater::rateCommissionByClass(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.COMMISSIONBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRetrocessionRater::rateExcessForTerm(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.EXCESSFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerLiabilityRetrocessionRater::rateBrokerageForPeril(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.BROKERAGEFORPERIL", 1.10);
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

double AmerLiabilityRetrocessionRater::rateExcessByAge(const AmerLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_LIABILITY_RETROCESSION.EXCESSBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
