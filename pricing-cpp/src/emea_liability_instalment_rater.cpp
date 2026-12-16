// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityInstalmentRater::EmeaLiabilityInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability instalment");
    }
}

double EmeaLiabilityInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityInstalmentRater::baseRate(const EmeaLiabilityInstalmentInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityInstalmentRater::validate(const EmeaLiabilityInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaLiabilityInstalmentRater::rateLoadingForTerm(const EmeaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSTALMENT.LOADINGFORTERM", 1.25);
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

double EmeaLiabilityInstalmentRater::rateReserveByAge(const EmeaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSTALMENT.RESERVEBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInstalmentRater::rateBrokerageForPeril(const EmeaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSTALMENT.BROKERAGEFORPERIL", 1.10);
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

double EmeaLiabilityInstalmentRater::rateReserveByRoute(const EmeaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSTALMENT.RESERVEBYROUTE", 1.00);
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

double EmeaLiabilityInstalmentRater::rateLoading(const EmeaLiabilityInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSTALMENT.LOADING", 0.85);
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

}  // namespace qnm::pricing
