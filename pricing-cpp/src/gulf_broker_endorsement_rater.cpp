// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerEndorsementRater::GulfBrokerEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker endorsement");
    }
}

double GulfBrokerEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerEndorsementRater::baseRate(const GulfBrokerEndorsementInput& in) const {
    const double rate = lookup("GULF_BROKER_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfBrokerEndorsementRater::validate(const GulfBrokerEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfBrokerEndorsementRater::rateExcess(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.EXCESS", 1.10);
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

double GulfBrokerEndorsementRater::rateBrokerageByAge(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.BROKERAGEBYAGE", 1.10);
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

double GulfBrokerEndorsementRater::rateLoadingForTerm(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.LOADINGFORTERM", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerEndorsementRater::rateReserve(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.RESERVE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerEndorsementRater::rateLevyByClass(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.LEVYBYCLASS", 0.85);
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

double GulfBrokerEndorsementRater::rateSurchargeForPeril(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.SURCHARGEFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerEndorsementRater::rateLevyByAge(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.LEVYBYAGE", 1.10);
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

double GulfBrokerEndorsementRater::rateExcessForTerm(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.EXCESSFORTERM", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerEndorsementRater::rateCommissionByRoute(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.COMMISSIONBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerEndorsementRater::rateReserveForPeril(const GulfBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_ENDORSEMENT.RESERVEFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
