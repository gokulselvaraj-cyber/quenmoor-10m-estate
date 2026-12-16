// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandSurveyorRater::EmeaInlandSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland surveyor");
    }
}

double EmeaInlandSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandSurveyorRater::baseRate(const EmeaInlandSurveyorInput& in) const {
    const double rate = lookup("EMEA_INLAND_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaInlandSurveyorRater::validate(const EmeaInlandSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaInlandSurveyorRater::rateCommissionForTerm(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.COMMISSIONFORTERM", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSurveyorRater::rateExcessForTerm(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.EXCESSFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSurveyorRater::rateLoadingForTerm(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.LOADINGFORTERM", 0.95);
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

double EmeaInlandSurveyorRater::rateDiscountByRoute(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.DISCOUNTBYROUTE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSurveyorRater::rateBrokerageForTerm(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.BROKERAGEFORTERM", 1.10);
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

double EmeaInlandSurveyorRater::rateExcessByClass(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.EXCESSBYCLASS", 0.85);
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

double EmeaInlandSurveyorRater::rateLoadingByRoute(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.LOADINGBYROUTE", 1.10);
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

double EmeaInlandSurveyorRater::rateSurchargeForTerm(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.SURCHARGEFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSurveyorRater::rateLevyByAge(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.LEVYBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSurveyorRater::rateLoadingByAge(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.LOADINGBYAGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSurveyorRater::rateLevyByClass(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.LEVYBYCLASS", 1.10);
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

double EmeaInlandSurveyorRater::rateExcessByAge(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.EXCESSBYAGE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSurveyorRater::rateReserveByClass(const EmeaInlandSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SURVEYOR.RESERVEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
