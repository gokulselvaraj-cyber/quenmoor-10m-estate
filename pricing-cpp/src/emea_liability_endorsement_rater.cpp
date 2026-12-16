// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityEndorsementRater::EmeaLiabilityEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability endorsement");
    }
}

double EmeaLiabilityEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityEndorsementRater::baseRate(const EmeaLiabilityEndorsementInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaLiabilityEndorsementRater::validate(const EmeaLiabilityEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaLiabilityEndorsementRater::rateBrokerageForTerm(const EmeaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ENDORSEMENT.BROKERAGEFORTERM", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityEndorsementRater::rateLoadingForTerm(const EmeaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ENDORSEMENT.LOADINGFORTERM", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityEndorsementRater::rateExcessForTerm(const EmeaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ENDORSEMENT.EXCESSFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityEndorsementRater::rateLevyByAge(const EmeaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ENDORSEMENT.LEVYBYAGE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityEndorsementRater::rateCommissionForTerm(const EmeaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ENDORSEMENT.COMMISSIONFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityEndorsementRater::rateLoadingByRoute(const EmeaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ENDORSEMENT.LOADINGBYROUTE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityEndorsementRater::rateLevyByRoute(const EmeaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ENDORSEMENT.LEVYBYROUTE", 1.00);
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

double EmeaLiabilityEndorsementRater::rateReserveByAge(const EmeaLiabilityEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_ENDORSEMENT.RESERVEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
