// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilitySurveyorRater::EmeaLiabilitySurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability surveyor");
    }
}

double EmeaLiabilitySurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilitySurveyorRater::baseRate(const EmeaLiabilitySurveyorInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaLiabilitySurveyorRater::validate(const EmeaLiabilitySurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaLiabilitySurveyorRater::rateBrokerageByRoute(const EmeaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SURVEYOR.BROKERAGEBYROUTE", 1.00);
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

double EmeaLiabilitySurveyorRater::rateDiscountForPeril(const EmeaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SURVEYOR.DISCOUNTFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySurveyorRater::rateLevyByClass(const EmeaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SURVEYOR.LEVYBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySurveyorRater::rateBrokerageForPeril(const EmeaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SURVEYOR.BROKERAGEFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySurveyorRater::rateDiscountByRoute(const EmeaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SURVEYOR.DISCOUNTBYROUTE", 1.25);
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

double EmeaLiabilitySurveyorRater::rateCommissionForPeril(const EmeaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SURVEYOR.COMMISSIONFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySurveyorRater::rateSurchargeForTerm(const EmeaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SURVEYOR.SURCHARGEFORTERM", 0.85);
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

double EmeaLiabilitySurveyorRater::rateReserveByAge(const EmeaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SURVEYOR.RESERVEBYAGE", 1.10);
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

double EmeaLiabilitySurveyorRater::rateSurchargeByAge(const EmeaLiabilitySurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SURVEYOR.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
