// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoSurveyorRater::EmeaCargoSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo surveyor");
    }
}

double EmeaCargoSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoSurveyorRater::baseRate(const EmeaCargoSurveyorInput& in) const {
    const double rate = lookup("EMEA_CARGO_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaCargoSurveyorRater::validate(const EmeaCargoSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaCargoSurveyorRater::rateCommissionByRoute(const EmeaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SURVEYOR.COMMISSIONBYROUTE", 0.95);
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

double EmeaCargoSurveyorRater::rateDiscountForTerm(const EmeaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SURVEYOR.DISCOUNTFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSurveyorRater::rateLoadingForPeril(const EmeaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SURVEYOR.LOADINGFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSurveyorRater::rateExcessByRoute(const EmeaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SURVEYOR.EXCESSBYROUTE", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSurveyorRater::rateReserve(const EmeaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SURVEYOR.RESERVE", 0.85);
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

double EmeaCargoSurveyorRater::rateDiscountByClass(const EmeaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SURVEYOR.DISCOUNTBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSurveyorRater::rateDiscountForPeril(const EmeaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SURVEYOR.DISCOUNTFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSurveyorRater::rateSurchargeByAge(const EmeaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SURVEYOR.SURCHARGEBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoSurveyorRater::rateBrokerageByRoute(const EmeaCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_SURVEYOR.BROKERAGEBYROUTE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
