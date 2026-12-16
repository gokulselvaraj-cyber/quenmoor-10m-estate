// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoSurveyorRater::AmerCargoSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo surveyor");
    }
}

double AmerCargoSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoSurveyorRater::baseRate(const AmerCargoSurveyorInput& in) const {
    const double rate = lookup("AMER_CARGO_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> AmerCargoSurveyorRater::validate(const AmerCargoSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerCargoSurveyorRater::rateExcessByAge(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.EXCESSBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSurveyorRater::rateLoadingForTerm(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.LOADINGFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSurveyorRater::rateExcessForPeril(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.EXCESSFORPERIL", 0.85);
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

double AmerCargoSurveyorRater::rateCommissionByRoute(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.COMMISSIONBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSurveyorRater::rateBrokerageByClass(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.BROKERAGEBYCLASS", 1.25);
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

double AmerCargoSurveyorRater::rateLevyByClass(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.LEVYBYCLASS", 1.00);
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

double AmerCargoSurveyorRater::rateReserveForTerm(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.RESERVEFORTERM", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSurveyorRater::rateReserveForPeril(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.RESERVEFORPERIL", 1.25);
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

double AmerCargoSurveyorRater::rateLoadingByAge(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.LOADINGBYAGE", 0.95);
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

double AmerCargoSurveyorRater::rateSurchargeForTerm(const AmerCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SURVEYOR.SURCHARGEFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
