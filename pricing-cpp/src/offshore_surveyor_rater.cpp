// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreSurveyorRater::OffshoreSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore surveyor");
    }
}

double OffshoreSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreSurveyorRater::baseRate(const OffshoreSurveyorInput& in) const {
    const double rate = lookup("OFFSHORE_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> OffshoreSurveyorRater::validate(const OffshoreSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double OffshoreSurveyorRater::rateBrokerageByAge(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.BROKERAGEBYAGE", 1.25);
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

double OffshoreSurveyorRater::rateCommissionForTerm(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.COMMISSIONFORTERM", 0.85);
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

double OffshoreSurveyorRater::rateSurchargeForTerm(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.SURCHARGEFORTERM", 0.95);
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

double OffshoreSurveyorRater::rateBrokerageForPeril(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.BROKERAGEFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSurveyorRater::rateDiscountForTerm(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.DISCOUNTFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSurveyorRater::rateLoadingForPeril(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.LOADINGFORPERIL", 0.95);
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

double OffshoreSurveyorRater::rateReserveByAge(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.RESERVEBYAGE", 0.85);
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

double OffshoreSurveyorRater::rateLevy(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.LEVY", 0.85);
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

double OffshoreSurveyorRater::rateCommissionByClass(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.COMMISSIONBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSurveyorRater::rateDiscountByClass(const OffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SURVEYOR.DISCOUNTBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
