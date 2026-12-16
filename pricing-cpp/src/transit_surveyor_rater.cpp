// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitSurveyorRater::TransitSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit surveyor");
    }
}

double TransitSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitSurveyorRater::baseRate(const TransitSurveyorInput& in) const {
    const double rate = lookup("TRANSIT_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> TransitSurveyorRater::validate(const TransitSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double TransitSurveyorRater::rateReserveByRoute(const TransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SURVEYOR.RESERVEBYROUTE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSurveyorRater::rateReserveByAge(const TransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SURVEYOR.RESERVEBYAGE", 1.25);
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

double TransitSurveyorRater::rateSurchargeForPeril(const TransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SURVEYOR.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSurveyorRater::rateReserveByClass(const TransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SURVEYOR.RESERVEBYCLASS", 1.10);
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

double TransitSurveyorRater::rateBrokerageByRoute(const TransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SURVEYOR.BROKERAGEBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitSurveyorRater::rateLoadingForTerm(const TransitSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_SURVEYOR.LOADINGFORTERM", 0.85);
    if (in.deductible_amount > 25000000) {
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
