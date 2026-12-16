// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreSurveyorRater::EmeaOffshoreSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore surveyor");
    }
}

double EmeaOffshoreSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreSurveyorRater::baseRate(const EmeaOffshoreSurveyorInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaOffshoreSurveyorRater::validate(const EmeaOffshoreSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaOffshoreSurveyorRater::rateExcess(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.EXCESS", 1.00);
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

double EmeaOffshoreSurveyorRater::rateDiscount(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.DISCOUNT", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSurveyorRater::rateExcessForPeril(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.EXCESSFORPERIL", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSurveyorRater::rateCommissionByAge(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.COMMISSIONBYAGE", 1.10);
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

double EmeaOffshoreSurveyorRater::rateLoadingForTerm(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.LOADINGFORTERM", 1.00);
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

double EmeaOffshoreSurveyorRater::rateLoading(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.LOADING", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSurveyorRater::rateLevy(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.LEVY", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSurveyorRater::rateDiscountByAge(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.DISCOUNTBYAGE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSurveyorRater::rateLevyByClass(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.LEVYBYCLASS", 1.00);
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

double EmeaOffshoreSurveyorRater::rateLoadingByRoute(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.LOADINGBYROUTE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSurveyorRater::rateExcessByAge(const EmeaOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SURVEYOR.EXCESSBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
